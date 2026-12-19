#include "model_palette_indices.h"
#include "shader_interface.h"
#include <bcrypt.h>
#include <algorithm>
#include <cstring>

namespace ds3content {
namespace {
// The two frozen SHEX instruction streams (stage/length, declarations and every instruction; Source815: actual781
// record0/record3 VS, independently inspected in785; both contain the full unbranched four-index palette block),
// recognised by their length and the SHA-256 of their bytes (D-0366: the game's shader code is not written here).
// Changes to any instruction/operand/declaration are outside this bounded qualification. These identify whole
// instruction streams, not program ids or DXBC hash allowlists.
struct FrozenStream{size_t bytes;const char* sha256;};
constexpr FrozenStream frozen_streams[]{
    {2884,"B341C832DBA47DEACB181FC36177B0353FCC915FB3AECC77F47355E88882529B"},   // record0
    {2816,"70061CE99AFB881C0786D4DFAD204119D56CCF5D1F08640D2E29B399F6D9BA5A"},   // record3
};
uint32_t Word(std::span<const uint8_t> bytes,size_t at) noexcept {
    uint32_t value{};std::memcpy(&value,bytes.data()+at,sizeof(value));return value;
}
std::span<const uint8_t> Instructions(std::span<const uint8_t> bytes) noexcept {
    // Called only after InspectShaderInterface validated directory and extents.
    const auto count=Word(bytes,28);
    for(uint32_t i=0;i<count;++i) {
        const size_t at=Word(bytes,32+size_t(i)*4);
        if(!std::memcmp(bytes.data()+at,"SHEX",4) || !std::memcmp(bytes.data()+at,"SHDR",4))
            return bytes.subspan(at+8,Word(bytes,at+4));
    }
    return {};
}
bool Hash(std::span<const uint8_t> bytes,std::array<char,65>& output) noexcept {
    std::array<uint8_t,32> digest{};
    if(BCryptHash(BCRYPT_SHA256_ALG_HANDLE,nullptr,0,const_cast<PUCHAR>(bytes.data()),
       static_cast<ULONG>(bytes.size()),digest.data(),static_cast<ULONG>(digest.size())))return false;
    constexpr char hex[]="0123456789ABCDEF";
    for(size_t i=0;i<digest.size();++i){output[i*2]=hex[digest[i]>>4];output[i*2+1]=hex[digest[i]&15];}
    output[64]=0;return true;
}
bool IsFrozenStream(std::span<const uint8_t> tokens) noexcept {
    std::array<char,65> digest{};
    for(const auto& stream:frozen_streams)
        if(tokens.size()==stream.bytes && Hash(tokens,digest) && !std::strcmp(digest.data(),stream.sha256))return true;
    return false;
}
uint32_t ComponentBytes(DXGI_FORMAT format) noexcept {
    switch(format) {
    case DXGI_FORMAT_R8G8B8A8_UINT:return 1;
    case DXGI_FORMAT_R16G16B16A16_UINT:return 2;
    case DXGI_FORMAT_R32G32B32A32_UINT:return 4;
    default:return 0;
    }
}
}
ModelPaletteIndexResult ValidateModelPaletteIndices(const CpuShaderProgram& program,
    const ModelPaletteIndexInputs& inputs) noexcept {
    ModelPaletteIndexResult result;
    try {
        if(program.bytecode.size()>1024*1024)return result;
        CpuShaderProgram frozen=program;
        if(frozen.stage!=ShaderStage::Vertex || frozen.model_major!=5 || frozen.model_minor) {
            result.status=ModelPaletteIndexStatus::Unsupported;return result;
        }
        const auto reflection=InspectShaderInterface(frozen);
        result.shader_bytecode=std::move(frozen.bytecode);
        if(!Hash(result.shader_bytecode,result.shader_sha256))return result;
        const auto tokens=Instructions(result.shader_bytecode);
        if(!IsFrozenStream(tokens)) {
            result.status=ModelPaletteIndexStatus::Unsupported;return result;
        }
        unsigned signature_matches{};
        for(const auto& input:reflection.inputs) {
            if(input.semantic=="BLENDINDICES" || input.shader_register==3) {
                if(input.semantic!="BLENDINDICES" || input.semantic_index || input.shader_register!=3 ||
                   input.system_value || input.component_type!=1 || input.mask!=15 || input.usage_mask!=15) {
                    result.status=ModelPaletteIndexStatus::Unsupported;return result;
                }
                ++signature_matches;
            }
        }
        if(signature_matches!=1){result.status=ModelPaletteIndexStatus::Unsupported;return result;}
        const ModelVertexElement* element=nullptr;
        if(inputs.elements.size()>256)return result;
        for(const auto& row:inputs.elements)if(row.semantic=="BLENDINDICES") {
            if(element || row.semantic_index || row.input_slot ||
               row.input_class!=D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA || row.instance_step_rate) {
                result.status=ModelPaletteIndexStatus::Unsupported;return result;
            }
            element=&row;
        }
        if(!element){result.status=ModelPaletteIndexStatus::Unsupported;return result;}
        const auto width=ComponentBytes(element->format);
        if(!width){result.status=ModelPaletteIndexStatus::Unsupported;return result;}
        if(!inputs.vertex_stride || inputs.vertex_stride>2048 ||
           element->byte_offset>inputs.vertex_stride || width*4>inputs.vertex_stride-element->byte_offset)
            return result;
        if(inputs.vertices.size()>256u*1024u*1024u ||
           inputs.vertex_count>inputs.vertices.size()/inputs.vertex_stride ||
           size_t(inputs.vertex_count)*inputs.vertex_stride!=inputs.vertices.size())return result;
        if(!inputs.object_rows || inputs.object_rows>4096 || !inputs.cancel_rows || inputs.cancel_rows>4096)
            return result;
        if(!inputs.vertex_count){result.status=ModelPaletteIndexStatus::Empty;return result;}
        for(uint32_t vertex=0;vertex<inputs.vertex_count;++vertex) {
            const size_t at=size_t(vertex)*inputs.vertex_stride+element->byte_offset;
            ++result.vertices_scanned;
            for(uint32_t lane=0;lane<4;++lane) {
                uint32_t index{};
                for(uint32_t byte=0;byte<width;++byte)
                    index|=uint32_t(inputs.vertices[at+size_t(lane)*width+byte])<<(byte*8);
                ++result.indices_scanned;result.max_index=(std::max)(result.max_index,index);
                const uint64_t object=uint64_t(index)+inputs.palette_base;
                if(index>=inputs.cancel_rows || object>=inputs.object_rows || object>UINT32_MAX) {
                    result.status=ModelPaletteIndexStatus::OutOfRange;return result;
                }
                result.max_object_index=(std::max)(result.max_object_index,static_cast<uint32_t>(object));
            }
        }
        result.status=ModelPaletteIndexStatus::InRange;return result;
    }catch(...){result.status=ModelPaletteIndexStatus::Invalid;return result;}
}
}
