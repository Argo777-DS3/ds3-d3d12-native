// I-0132 R12a (R12-PLAN « R12a's design », « The game's files for the overlay »): the native overlay's engine side. DS3's menu
// fonts are read from the game's own memory, where its menus loaded them: the Scaleform repository (GfxRepositoryImp, the global
// [image+0x4796CE8]) keeps each file the game's file requests read under its resolved path (data1:/font/<family>/font.gfx,
// OBSERVED in i132-r12a3-overlay to i132-r12a5-overlay), the node's bytes at +0x60 and size at +0x68. The repository's lookup
// (FUN_140E0E980) takes no lock while the game's file completions insert and remove nodes on another thread than the engine's
// (OBSERVED in i132-r12a6-overlay and i132-r12a7-overlay-debug), so the module never calls it: an observer of the insertions (FUN_140E0EA10, pass-through) keeps the
// node of each family as it is inserted, and the engine thread copies the bytes from that node (guarded reads) once, then parses them
// (font_outline.h); never a copy beside the module. The test screen (rekindled-overlay-test.flag, a test tool; the settings pages are the game's own since D-0271)
// draws a panel and lines of text in DS3's fonts above the game's UI, on the title, the menus and in play, shown 3 s and hidden 1 s in
// turn (the frame graph's plan key with and without the overlay, R12a's final review M3); one row names each font read and the
// overlay's counts. The observer is installed by default since I-0132 R12d (the precompile screen's words; no-rekindled-overlay.flag
// leaves the overlay out).
#pragma once
namespace rekindled_overlay {
namespace ov=ds3native::overlay;namespace ft=ds3native::font;
// The families of the menus (FONTS-LANGUAGES-NATIVE §4; STUDY-R12-SETTINGS-PAGE §3.2): the titles' TsukuOldMinPro, the European
// languages' body TsukuMinPro, English's body MatisseProN; since R12h's sixth tranche the other languages' own (FONTS-LANGUAGES-NATIVE
// §2, folders as the Data1 index names them): Japanese's and Traditional Chinese's TsukuMinProSub, Polish, Hangul, SimplifiedChinese,
// TraditionalChinese, each read only when the game loads it (its language's run). `key` is the family's folder in lower case, as the
// inserted paths are compared (« /font/tsukuminpro/ » never matches TsukuMinProSub's folder); `node` the repository's node the
// observer saw inserted (0 until then).
struct FontSlot {const wchar_t* path;const wchar_t* key;const char* name;std::atomic<uintptr_t> node{};std::shared_ptr<const ft::Font> font;
    std::unique_ptr<ov::GlyphCache> cache;bool requested{},failed{};uintptr_t failed_node{};};
FontSlot fonts[]={{L"data1:/font/TsukuOldMinPro/font.gfx",L"/font/tsukuoldminpro/","TsukuOldMinPro"},{L"data1:/font/TsukuMinPro/font.gfx",L"/font/tsukuminpro/","TsukuMinPro"},
    {L"data1:/font/MatisseProN/font.gfx",L"/font/matissepron/","MatisseProN"},{L"data1:/font/TsukuMinProSub/font.gfx",L"/font/tsukuminprosub/","TsukuMinProSub"},
    {L"data1:/font/Polish/font.gfx",L"/font/polish/","Polish"},{L"data1:/font/Hangul/font.gfx",L"/font/hangul/","Hangul"},
    {L"data1:/font/SimplifiedChinese/font.gfx",L"/font/simplifiedchinese/","SimplifiedChinese"},
    {L"data1:/font/TraditionalChinese/font.gfx",L"/font/traditionalchinese/","TraditionalChinese"}};
bool TestRequested() noexcept {static const bool on=ModuleFlag(L"rekindled-overlay-test.flag");return on;}
// I-0132 R12d: the overlay's screens, off with no-rekindled-overlay.flag. A refused observer (the step review's L3: an optional overlay
// never stops the start) leaves the screens without DS3's fonts (the precompile screen's bar still drawn: the second review's L-1).
std::atomic<bool> observer_refused{};
bool Enabled() noexcept {static const bool off=ModuleFlag(L"no-rekindled-overlay.flag");return !off;}
// The observer (pass-through) of the repository's insertions, FUN_140E0EA10(repository, const wchar_t* path, data, size) -> node (the
// file caps' completion, FUN_1404F1370; 4 register arguments, the node in RAX: as the decompiled caller passes and reads them). A
// family's node is kept once the original insertion has returned (its bytes copied in). The first 8 paths and every font path are
// named in rows (32 at most) with the inserting thread (the engine thread's in its own row, M2's comparison).
using RepositoryInsert=uintptr_t(*)(uintptr_t,const wchar_t*,uintptr_t,uint64_t);
RepositoryInsert repository_insert_original{};std::atomic<uint32_t> repository_inserts{};
std::atomic<bool> precompile_page_shown{};   // R12h: the page up (its fonts read only then; the final review's L2)
std::atomic<bool> precompile_screen_over{};   // below (R12d)
// A path's lower-case copy in `out` (at most its 127 first characters), and whether it holds `key` (lower case); no allocation (R12d's
// second review M-1: the observer stays on for the session, every insertion, so the fonts the menus load after the precompile screen are
// seen for R12e).
bool PathHas(const wchar_t* path,const wchar_t* key,wchar_t (&out)[128]) noexcept {
    size_t n=0;for(;path && path[n] && n<127;++n)out[n]=wchar_t(towlower(path[n]));out[n]=0;return std::wcsstr(out,key)!=nullptr;}
// I-0138 tranche 5b (options_film.h; 02b's Graphics tab): the options film as the game hands it to the repository, given three more
// slots for the Graphics tab when it is the shipped film byte for byte (its SHA-256, and the result's: the bytes checked offline
// on the game's film, parsed again). The repository's node copies the bytes it is given (FUN_140E0F3C0: an allocation of the size,
// a copy), so the patched bytes live only across the call. `out` stays empty when the film is left as it is; the tab is told
// the slots it has either way (options_film_slots). no-options-film-slots.flag, or no-rekindled-graphics.flag, leaves the film.
void OptionsFilmWithSlots(std::vector<uint8_t>& out,uintptr_t data,uint64_t size) noexcept {
    namespace of=ds3native::options_film;const char* result="patched";uint32_t slots=of::kFilmSlots;
    try{
        static const bool off=ModuleFlag(L"no-options-film-slots.flag") || ModuleFlag(L"no-rekindled-graphics.flag");
        std::vector<uint8_t> bytes(size);char hash[65]{};std::optional<std::vector<uint8_t>> added;
        if(off)result="off";
        else if(!Read(data,bytes.data(),bytes.size()))result="unreadable";
        else if(!ds3content::Sha256(bytes.data(),bytes.size(),hash) || std::strcmp(hash,of::kFilmSha256))result="not the shipped film";
        else if(!(added=of::AddSlots(bytes,of::kGraphicsSprite,of::kGraphicsCharacter,of::kAddedSlots)) ||
                !of::RetypeSlot(*added,of::kGraphicsSprite,of::kRetypedSlot,of::kSlotChoice))result="refused";   // tranche 5d: the sixth slot's kind
        else if(!ds3content::Sha256(added->data(),added->size(),hash) || std::strcmp(hash,of::kPatchedSha256))result="another result";
        else {out=std::move(*added);slots=of::kSlotsWanted;}}
    catch(...){out.clear();result="failed";slots=of::kFilmSlots;}
    options_film_slots.store(slots);
    static std::atomic<uint32_t> rows{};if(rows.fetch_add(1)<8){char row[192]{};
        sprintf_s(row,"{\"event\":\"native_options_film\",\"slots\":%u,\"result\":\"%s\",\"bytes\":%llu,\"thread\":%lu}\n",slots,result,static_cast<unsigned long long>(out.empty()?size:out.size()),GetCurrentThreadId());Log(row);}}
uintptr_t RepositoryInsertObserved(uintptr_t repository,const wchar_t* path,uintptr_t data,uint64_t size) noexcept {
    wchar_t lower[128]{};std::vector<uint8_t> film;   // the options film with its added slots, alive across the insertion
    if(path && data && size==ds3native::options_film::kFilmBytes && PathHas(path,L"/02_040_optionsetting.gfx",lower))OptionsFilmWithSlots(film,data,size);
    const uintptr_t node=repository_insert_original(repository,path,film.empty()?data:reinterpret_cast<uintptr_t>(film.data()),film.empty()?size:film.size());
    const uint32_t n=repository_inserts.fetch_add(1);bool font_path=false;
    font_path=path && PathHas(path,L"/font/",lower);
    if(font_path && node)for(auto& slot:fonts)if(std::wcsstr(lower,slot.key))slot.node.store(node,std::memory_order_release);
    static std::atomic<uint32_t> logged{};if(TestRequested() && (n<8 || font_path) && logged.fetch_add(1)<32){   // the test runs' rows only (L1)
        char text[160]{};for(size_t k=0;path && path[k] && k+1<sizeof(text);++k){const wchar_t c=path[k];text[k]=(c<32 || c>126 || c=='"' || c=='\\')?'?':char(c);}
        char row[320]{};sprintf_s(row,"{\"event\":\"native_overlay_repository_insert\",\"n\":%u,\"path\":\"%s\",\"bytes\":%llu,\"node\":%s,\"thread\":%lu}\n",n,text,(unsigned long long)size,node?"true":"false",GetCurrentThreadId());Log(row);}
    return node;}
bool InstallRepositoryObserver() noexcept {
    if(MH_CreateHook(reinterpret_cast<void*>(image+0xE0EA10),reinterpret_cast<void*>(&RepositoryInsertObserved),reinterpret_cast<void**>(&repository_insert_original))==MH_OK)return true;
    observer_refused=true;Log("{\"event\":\"native_overlay_state\",\"observer\":false}\n");return false;}
// The bytes of a node the observer kept (guarded reads; none when they cannot be read).
std::optional<std::vector<uint8_t>> NodeBytes(uintptr_t node) noexcept {
    try{
        uintptr_t data{};int32_t size{};
        if(!node || !Read(node+0x60,&data,8) || !Read(node+0x68,&size,4) || !data || size<=0 || size>(64<<20))return std::nullopt;
        std::vector<uint8_t> bytes(static_cast<size_t>(size));if(!Read(data,bytes.data(),bytes.size()))return std::nullopt;
        return bytes;
    }catch(...){return std::nullopt;}}
// A « CFX » movie (zlib after its 8-byte header) inflated; a « GFX » or « FWS » one as it is.
std::optional<std::vector<uint8_t>> Inflated(std::vector<uint8_t> movie){
    if(movie.size()<8)return std::nullopt;
    if(movie[0]!='C')return movie;
    const uint32_t length=uint32_t(movie[4])|(uint32_t(movie[5])<<8)|(uint32_t(movie[6])<<16)|(uint32_t(movie[7])<<24);
    if(length<8 || length>(128u<<20))return std::nullopt;
    std::vector<uint8_t> out(length);std::memcpy(out.data(),movie.data(),8);out[0]='G';
    uLongf produced=length-8;if(uncompress(out.data()+8,&produced,movie.data()+8,uLong(movie.size()-8))!=Z_OK)return std::nullopt;
    out.resize(8+produced);return out;}
// A family the game did not load (TsukuMinPro in English: MatisseProN lacks ë, î, ï, ù, û, ÿ, œ, æ and their capitals, read offline on
// the game's file) is requested once through the game's own file request, as its menus request theirs (FUN_140E5A2F0 at 140E5A642:
// FUN_140503D30(the file manager [image+0x47559C8], the resolved wide path, 0, 0), the returned cap kept by the caller): the cap is kept
// for the session (never released, so its bytes stay in the repository), asked once a font of the game's own has arrived (its file
// system up).
void RequestFamily(FontSlot& slot) noexcept {
    if(slot.requested)return;slot.requested=true;
    uintptr_t manager{};const bool ok=image && Read(image+0x47559C8,&manager,8) && manager;
    uintptr_t cap{};if(ok)cap=reinterpret_cast<uintptr_t(*)(uintptr_t,const wchar_t*,uintptr_t,uint32_t)>(image+0x503D30)(manager,slot.path,0,0);
    char row[200]{};sprintf_s(row,"{\"event\":\"native_overlay_font_request\",\"family\":\"%s\",\"manager\":%s,\"cap\":%s}\n",slot.name,ok?"true":"false",cap?"true":"false");Log(row);}
// Each frame on the engine thread: a family whose node has been seen is read and parsed (its time named in its row). `title_only`
// (R12e, the step review's M1): the titles' family alone (the title's word; MatisseProN's or TsukuMinPro's 95 to 110 ms never spent at
// the title).
void ReadFonts(bool title_only=false) {
    static uint64_t frame{};++frame;
    // The final review's L1: the request (TsukuMinPro, 8.4 MB kept) only for the overlay test until a screen needs that family (R12e).
    if(TestRequested() && (fonts[0].font || fonts[2].font) && !fonts[1].font && !fonts[1].node.load(std::memory_order_acquire) && frame>120)RequestFamily(fonts[1]);
    for(size_t i=0;i<std::size(fonts);++i){auto& slot=fonts[i];
        if(slot.font || slot.failed || (title_only && i!=0))continue;
        const uintptr_t node=slot.node.load(std::memory_order_acquire);if(!node || node==slot.failed_node)continue;   // a new node tried again
        LARGE_INTEGER t0{},t1{},f{};QueryPerformanceCounter(&t0);QueryPerformanceFrequency(&f);
        auto bytes=NodeBytes(node);
        if(!bytes){slot.failed_node=node;char row[200]{};sprintf_s(row,"{\"event\":\"native_overlay_font\",\"family\":\"%s\",\"read\":false,\"reason\":\"node\"}\n",slot.name);Log(row);continue;}
        const size_t raw=bytes->size();auto movie=Inflated(std::move(*bytes));
        auto read=movie?ft::ReadFonts(*movie):std::vector<ft::Font>{};QueryPerformanceCounter(&t1);
        const double ms=double(t1.QuadPart-t0.QuadPart)*1000.0/double(f.QuadPart);
        char row[360]{};
        if(read.empty()){slot.failed=true;sprintf_s(row,"{\"event\":\"native_overlay_font\",\"family\":\"%s\",\"bytes\":%zu,\"read\":false,\"ms\":%.1f}\n",slot.name,raw,ms);Log(row);continue;}
        auto font=std::make_shared<const ft::Font>(std::move(read.front()));
        std::string name=font->name.substr(0,48);for(auto& c:name)if(c=='"' || c=='\\' || static_cast<unsigned char>(c)<32 || static_cast<unsigned char>(c)>126)c='?';
        sprintf_s(row,"{\"event\":\"native_overlay_font\",\"family\":\"%s\",\"bytes\":%zu,\"read\":true,\"name\":\"%s\",\"glyphs\":%zu,\"kerning\":%zu,\"layout\":%s,\"ms\":%.1f,\"requested\":%s}\n",
            slot.name,raw,name.c_str(),font->glyphs.size(),font->kerning.size(),font->has_layout?"true":"false",ms,slot.requested?"true":"false");Log(row);
        slot.cache=std::make_unique<ov::GlyphCache>(font,0x52454B00ull+2*i,1024);slot.font=std::move(font);}}
// R12a's second tranche: DS3's menu pieces from the textures its menus loaded (01_common.tpf's MENU_* entries, held by the native's
// texture ingress under their entry names), sampled as they are. The rectangles are in texels, measured on the decoded textures
// (R12-PLAN « The pieces »: alpha bounding boxes of MENU_OptionBase and MENU_ItemParts): the Options pages' dark torn-edged panel,
// the orange glow behind a selected row, the thin rule (white in the texture, tinted gold here by eye on the stills: the films' colour
// transforms are not read). The rectangles hold for the measured sizes only: a texture of that name with another size is refused
// (named in its row), as a variant or a mod would draw wrong parts. A record withdrawn by the ingress is dropped and looked up again.
struct PieceTexture {const char* name;uint64_t identity;uint32_t width,height;std::shared_ptr<const bootstrap::NativeTextureRecord> record;uint32_t said{};};
PieceTexture piece_textures[]={{"MENU_OptionBase",0x52454B10ull,2048,1024},{"MENU_ItemParts",0x52454B11ull,1024,512}};
struct Piece {size_t texture;float u0,v0,u1,v1;};
constexpr Piece kPanel{0,4,0,1216,684},kCursorGlow{1,5,77,412,116},kRule{1,10,4,410,6};   // the glow's rows 77-115 (its profile, the final review's M1)
void FindPieces() {
    static uint64_t frame{};if((++frame%30)!=1)return;
    for(auto& piece:piece_textures){
        if(piece.record && !piece.record->withdrawn.load())continue;   // the step review's L1: a withdrawn record looked up again
        piece.record=textures.FindByName(piece.name);if(!piece.record)continue;
        const auto& d=piece.record->description;const bool fits=d.width==piece.width && d.height==piece.height;
        if(piece.said<4){++piece.said;char row[260]{};
            sprintf_s(row,"{\"event\":\"native_overlay_piece\",\"name\":\"%s\",\"width\":%u,\"height\":%u,\"format\":%d,\"generation\":%llu,\"used\":%s}\n",
                piece.name,d.width,d.height,int(d.format),(unsigned long long)piece.record->generation,fits?"true":"false");Log(row);}
        if(!fits)piece.record.reset();}}
// A piece's quad (output pixels) and its texture added to the frame (none while the texture is not there).
bool DrawPiece(ov::Frame& frame,const Piece& piece,float x0,float y0,float x1,float y1,std::array<float,4> colour) {
    const auto& texture=piece_textures[piece.texture];if(!texture.record)return false;
    ov::Image picture;picture.identity=texture.identity;picture.version=texture.record->generation;   // the step review's M1: a new record, a new block
picture.width=texture.record->description.width;picture.height=texture.record->description.height;
    picture.external=texture.record->resource.Get();picture.owner=texture.record;
    const int32_t index=ov::ImageIndex(frame,picture);if(index<0)return false;
    frame.quads.push_back({x0,y0,x1,y1,piece.u0,piece.v0,piece.u1,piece.v1,colour,index});return true;}
// The chains: the titles' TsukuOldMinPro first, the body's the game's own (MatisseProN in English, else TsukuMinPro), each with the
// others behind it for a code it lacks.
std::array<ov::GlyphCache*,3> TitleChain() noexcept {return {fonts[0].cache.get(),fonts[1].cache.get(),fonts[2].cache.get()};}
std::array<ov::GlyphCache*,3> BodyChain() noexcept {return {fonts[2].cache.get(),fonts[1].cache.get(),fonts[0].cache.get()};}
bool AnyFont() noexcept {for(auto& slot:fonts)if(slot.cache)return true;return false;}
uint32_t Missing() noexcept {uint32_t n{};for(auto& slot:fonts)if(slot.cache)n+=slot.cache->Missing();return n;}
// The test screen, laid out in DS3's 1280x720 units scaled by the output height; shown 180 frames, hidden 60, in turn.
void BuildTest(uint32_t width,uint32_t height) {
    static uint64_t frames{};const bool shown=(frames++%240)<180;
    const auto title_chain=TitleChain(),body_chain=BodyChain();const ov::Chain title(title_chain),body(body_chain);
    if(!shown || !AnyFont() || !width || !height){renderer.SetOverlay(nullptr);return;}
    auto frame=std::make_shared<ov::Frame>();frame->width=width;frame->height=height;
    const float s=float(height)/720.f,x0=float(width)*0.5f-420.f*s,y0=150.f*s;
    // The panel and the rule: DS3's own pieces once its menus loaded them (a plain panel and line before).
    const float panel_height=840.f*s*(kPanel.v1-kPanel.v0)/(kPanel.u1-kPanel.u0);   // L7: the panel at its own aspect
    if(!DrawPiece(*frame,kPanel,x0,y0,x0+840.f*s,y0+panel_height,{1,1,1,1}))frame->quads.push_back({x0,y0,x0+840.f*s,y0+400.f*s,0,0,0,0,{0.02f,0.02f,0.02f,0.82f},-1});
    if(!DrawPiece(*frame,kRule,x0+40.f*s,y0+86.f*s,x0+800.f*s,y0+88.f*s,{0.78f,0.62f,0.36f,1}))
        frame->quads.push_back({x0+40.f*s,y0+86.f*s,x0+800.f*s,y0+88.f*s,0,0,0,0,{0.78f,0.56f,0.24f,0.9f},-1});
    (void)DrawPiece(*frame,kCursorGlow,x0+40.f*s,y0+140.f*s+48.f*s-31.f*s,x0+800.f*s,y0+140.f*s+48.f*s+11.f*s,{1,1,1,0.85f});   // the « selected » second line
    ov::TextStyle heading;heading.pixels=std::round(38.f*s);heading.colour={0.92f,0.88f,0.80f,1};heading.scale=s;
    heading.shadow.blur=uint32_t((std::clamp)(std::lround(s),1L,long(ov::GlyphCache::kPad)));   // the shadow's blur with the output
    ov::TextStyle line=heading;line.pixels=std::round(24.f*s);line.colour={0.82f,0.80f,0.76f,1};
    ov::TextStyle dim=line;dim.colour={0.45f,0.44f,0.42f,1};
    ov::DrawText(*frame,title,ov::Utf8("Dark Souls III: Rekindled"),x0+40.f*s,y0+70.f*s,heading);
    const char* lines[]={"Ray tracing \xE2\x80\x94 Path tracing","Qualit\xC3\xA9 des r\xC3\xA9glages : \xC2\xAB \xC3\x89lev\xC3\xA9 \xC2\xBB","Nettet\xC3\xA9, aberration chromatique, vignettage",
        "AVWAY Tokyo Kerning: To Ta Te Yo \xC5\x93 \xC3\xAF \xC3\xBB"};
    float y=y0+140.f*s;for(const char* text:lines){ov::DrawText(*frame,body,ov::Utf8(text),x0+60.f*s,y,line);y+=48.f*s;}
    ov::DrawText(*frame,body,ov::Utf8("G\xC3\xA9n\xC3\xA9ration d'images (indisponible sans DLSS)"),x0+60.f*s,y,dim);
    renderer.SetOverlay(std::move(frame));}
// I-0132 R12e, the crackle (Thomas, 2026-11-12 08:54: the bonfires' crackling at the title): the game's own fire loop played while the
// title's music plays, through the game's own menu sound path (MENU-AUDIO-NATIVE §3, read in the DS3 mirror 2026-11-12):
// FUN_1404AD510(out, category, id, -1) forms the event's name and issues it, writing its 8-byte handle {id, serial} into `out`;
// FUN_141A29EB0(handle) stops it; an empty handle holds the sound system's invalid pair [144932300], [144932304]. The title's music is
// switched by FUN_14076BBA0(sound object, id) (the menu sound object's method, also in its table [1449D74BC]; FUN_14076B920(id), called
// by the TitleTopDialog's constructor FUN_140AD8900 and by FUN_140ADA260 with id 1, m000000001, only jumps to it: the step review's M1)
// and stopped by FUN_14076B9F0 (FUN_140AE8930, the title dialog's step leaving for the game, and FUN_140AE8AB0; also in the table):
// a pass-through observer of FUN_14076BBA0 itself (every caller and the table's) starts the crackle after a switch that leaves the
// object's current music (+0x10) at 1 and stops it after a switch to any other music; R12h's detour of the music's stop (15
// ObserveBgmStop, one detour for both) stops it after the stop, so the crackle is installed only with that detour (the final review's
// L1, L2: a crackle that could never stop). While the precompile page is up a switch's start waits for its end (Resume, from Step:
// the final review's M1); the page itself starts the same event under its fire (StartFromPage, R12h's fifth tranche, Thomas
// 2026-11-12 18:17: the game's own sound for the page's fire, not a synthesised one) and the title's switch then finds it playing, so
// the fire's sound goes on from the page into the title; a failed issue is not retried until the music stops or changes (its L3),
// but for the page's own retries. The requests come on the engine thread (r12h-mu-page3: the game's and R12h's release on one
// thread); the lock is a guard. Every visit to the title (a return from play builds a new TitleTopDialog) starts it again; the Load Game list and the Options keep it, as they keep the music. The event's loop and its level (the SE volume) are the game's;
// that it sounds at the title, played with no position as the menu sounds are, is INFERRED until a run and Thomas's ear (the step
// review's L3). no-title-crackle.flag leaves it out; a refused hook only writes a row (an optional sound never stops the start).
namespace page_music {bool HoldTitle(uintptr_t sound,int32_t id) noexcept;void DropHeld() noexcept;void PassedThrough(int32_t id) noexcept;}   // I-0152: the title's switch held under the page's own music (below)
namespace title_crackle {
// The event: s444444441 (category 5, the letter table [142786578]'s « s »), in the resident fdp_main.fev (I-0069's list). The
// bonfire's own effect asks for it (the effects' sound request FUN_140D53940 under the effect node's update, the same caller chain
// at the High Wall's and at Firelink's bonfire: r12h-fire-census-m30 and -m40, audio-census.flag); Firelink's adds s444444444. That
// it is the crackle Thomas hears at a bonfire is INFERRED (by its caller and its zones), his ear to confirm.
constexpr uint32_t kCategory=5;constexpr int32_t kId=444444441;
using SwitchBgm=void(__fastcall*)(uintptr_t,int32_t);SwitchBgm switch_bgm_original{};
std::mutex lock;uint32_t handle[2]{};bool playing{},failed{},pending{},from_page{};uint64_t starts{},stops{};
// The sound system's readiness, read without making it: FUN_141A37810 returns the singleton [1449323B8], making it on first use, and
// the issue FUN_141A2CFE0 answers the invalid pair unless its byte +0x698 is set (read in the DS3 mirror 2026-11-12). Read here so
// that the page, earlier than any menu sound, never makes the singleton itself; an unset byte means not yet.
bool SoundReady() noexcept {uintptr_t system{};uint8_t ready{};return Read(image+0x49323B8,&system,8) && system && Read(system+0x698,&ready,1) && ready;}
void Row(const char* what,bool valid) noexcept {
    constexpr char letters[]="acfopsmvxbgyze";char row[256]{};
    sprintf_s(row,"{\"event\":\"native_title_crackle\",\"%s\":true,\"name\":\"%c%09d\",\"handle_valid\":%s,\"starts\":%llu,\"stops\":%llu}\n",what,
        kCategory<sizeof(letters)-1?letters[kCategory]:'?',kId,valid?"true":"false",(unsigned long long)starts,(unsigned long long)stops);Log(row);}
// Under the lock: the handle stopped (the event playing), neither `pending` nor `failed` touched.
void StopLocked() noexcept {
    if(!playing)return;playing=from_page=false;++stops;
    reinterpret_cast<uintptr_t(__fastcall*)(uint32_t*)>(image+0x1A29EB0)(handle);Row("stopped",true);}
// I-0152 (the step review's M1): a stop of the game's own (FUN_14076B9F0's observer) or a switch away from m1 also drops a switch held
// under the page: the game's last request wins.
void Stop() noexcept {page_music::DropHeld();const std::lock_guard hold(lock);failed=pending=false;StopLocked();}
// The game's calls (FUN_1404AD510, FUN_141A29EB0) run under the lock: neither reaches FUN_14076BBA0 or FUN_14076B9F0 in the mirror
// (FUN_1404AD510 calls FUN_1404AD2D0, FUN_1407CE930, FUN_141A298B0; FUN_141A29EB0 posts a message), so no re-entry (the step review's
// L-c). FUN_1407CE930's body FUN_1407CEC40 (read 2026-11-12) goes, unless the sound is muted ([144769280]: a stored handle copied),
// through FUN_141A2CFE0 (the +0x698 gate below, else the sound system's table +0x40) and FUN_141A29D00 (nothing for the invalid pair,
// else a message posted to the sound system's +0xD0 queue): only the sound system itself, made and ready by then (SoundReady).
// Under the lock: one issue, the handle kept when it is valid; `pending` and `failed` left to the callers.
bool IssueLocked() noexcept {
    uint32_t invalid[2]{};if(playing || !SoundReady() || !Read(image+0x4932300,invalid,8))return false;
    uint32_t issued[2]{invalid[0],invalid[1]};
    reinterpret_cast<uintptr_t(__fastcall*)(uint32_t*,uint32_t,int32_t,int32_t)>(image+0x4AD510)(issued,kCategory,kId,-1);
    handle[0]=issued[0];handle[1]=issued[1];++starts;playing=issued[0]!=invalid[0];Row("started",playing);return true;}
// `held`: Resume's start, dropped if a Stop came since (its L-b).
void Start(bool held=false) noexcept {
    const std::lock_guard hold(lock);if(held && !pending)return;pending=false;if(playing || failed)return;
    if(IssueLocked())failed=!playing;}
bool PageUp() noexcept {return precompile_page_shown.load() && !precompile_screen_over.load();}
void __fastcall ObserveSwitchBgm(uintptr_t sound,int32_t id) noexcept {
    // I-0152: a switch of the game's own made while the page plays its music is held until the page's end (page_music::Stop
    // makes it then); the title's m1 held so counts as the title's request under the page, as before. A switch let through (the page's
    // own music) drops a held one and ends the page's ownership of that music (PassedThrough).
    // (The step review's L1: a later held switch to another music drops the title's start held before it.)
    if(page_music::HoldTitle(sound,id)){const std::lock_guard hold(lock);pending=id==1;return;}
    switch_bgm_original(sound,id);page_music::PassedThrough(id);
    int32_t current{-1};if(!sound || !Read(sound+0x10,&current,4))return;
    if(current!=1){Stop();return;}
    if(PageUp()){const std::lock_guard hold(lock);pending=true;return;}
    Start();}
// From Step on the engine thread: a start held under the page, once the page is over and the title's music still the current one.
void Resume() noexcept {
    {const std::lock_guard hold(lock);if(!pending || PageUp())return;}
    uintptr_t sound{};int32_t current{-1};
    if(!Read(image+0x4763868,&sound,8) || !sound || !Read(sound+0x10,&current,4) || current!=1){const std::lock_guard hold(lock);pending=false;return;}
    Start(true);}
// From the precompile page's drawn frames on the engine thread (16b page_fx::StartSound): the event under the page's fire. Tried every
// 0.5 s: while the sound system is not ready (SoundReady) nothing is issued; once it is, an issue answered with the invalid pair is
// tried again, 40 times at most (20 s). Why one would be is not read (INFERRED, the final review's L1: the name is resolved later on
// the sound thread, so an unknown name likely comes back valid and silent). One row when it first waits, one when it starts or gives up.
constexpr uint32_t kPageTries=40;
void StartFromPage() noexcept {
    static uint64_t first{},next{};static uint32_t tries{};static bool waited{},gave_up{};
    const uint64_t now=GetTickCount64();if(!first)first=now;
    {const std::lock_guard hold(lock);if(playing || gave_up || now<next)return;}
    next=now+500;
    if(!SoundReady()){if(!waited){waited=true;Log("{\"event\":\"native_precompile_fire_sound\",\"waiting\":\"sound_system\"}\n");}return;}
    // The page's own issue (the step review's M1): neither the title's `pending` nor its `failed` touched, so a title start held under
    // the page, or one after it, still tries as before.
    bool now_playing{};{const std::lock_guard hold(lock);if(!IssueLocked())return;now_playing=playing;from_page=playing;}
    ++tries;
    if(now_playing || tries>=kPageTries){gave_up=!now_playing;char row[160]{};
        sprintf_s(row,"{\"event\":\"native_precompile_fire_sound\",\"%s\":true,\"tries\":%u,\"after_ms\":%llu}\n",now_playing?"started":"gave_up",tries,(unsigned long long)(now-first));Log(row);}}
// The page's overlay lost (no drawn page, no sound: R12h's second tranche, its final review's M1): the event stopped only if the page
// started it (a title's start stays the title's), and a title start held under the page kept (the step review's L1).
void StopFromPage() noexcept {const std::lock_guard hold(lock);if(from_page)StopLocked();}
// The page's end (its `over`, Step's catches; the final review's M1): the page's event kept only when the title is there to take it
// over (a switch of the game's own to m1 seen under the page, `pending`: since I-0151 the page asks for its own music itself (m1, since I-0152 Firelink's), past this observer,
// so the sound object's +0x10 no longer tells the title's request from the page's); otherwise stopped, so it never plays over the
// start logos, and the title's switch issues it again.
void PageOver() noexcept {const std::lock_guard hold(lock);if(from_page && !pending)StopLocked();}
// I-0151: whether the game's own title asked for m1 under the page (the same `pending`), for page_music's end (which asks nothing
// without this observer).
bool TitleAskedUnderPage() noexcept {const std::lock_guard hold(lock);return pending;}
}
// I-0151 (Thomas, 2026-11-30 12:57-12:59: the page's music a sound of the game's own files; R12h's third tranche played his own FLAC,
// which cannot be shared, through Media Foundation and waveOut, the game's title music held meanwhile; all of it gone): the game's own
// title music, m000000001 (fdp_smain, I-0069 MENU-AUDIO-NATIVE §2), asked for under the page through the game's own switch, the menu
// sound object's FUN_14076BBA0(object, 1) (FUN_14076B920's body; read in Thomas's Ghidra 2026-12-18, also in the mirror export's
// FUN_14076B920 through its jump: nothing without the object [144763868]; unless +0x10 already holds the id and its handle +0x1DC
// plays (FUN_141A29BB0), the old music stopped and m<id> issued through FUN_1404AD510 in category 6, +0x10 set to the id), unless
// the game already asked for m1 (+0x10 at 1, playing or not: the game's own request, left alone, no switch). A title request made
// under the page (the TitleTopDialog's FUN_14076B920(1)) then finds it playing and leaves it: one music from the page into the
// title (by that code; run i151-p6-hold: the title asked under the held page, no cut). Called through the crackle's trampoline, past
// its observer, so that title_crackle sees the game's switches only. Asked once a drawing of the page, 3 s into it (kWaitMs; up to kBankMs while I-0152's bank loads), on its drawn frames (the engine thread, where the game
// makes these requests), once the sound system is ready and the object made; one row a second later or at the page's end, whichever
// comes first: the object's music, whether its handle plays (FUN_141A29BB0, a query) and two floats of the sound module, current and
// target ([144769290] +0x15C, +0x160: the music's volume by MENU-AUDIO-NATIVE §4's reading, INFERRED there from the order of the
// configuration's keys).
// The page's end or its lost overlay (Stop; the step review's H1, M1): unless the page found m1 already asked for (+0x10 at 1 before
// its ask: a title there before the page, the second and third step reviews' M2 and M1; only the game's switch writes 1 there, a
// page's stop leaving -1), or the game's own title asked for m1 under the page, or the music is no longer m1, the page's m1 is
// stopped by the game's own stop FUN_14076B9F0 past its observer (its trampoline: the crackle's own end is PageOver's; the switch
// stops an old music through FUN_1407CF740 directly, the call FUN_14076B9F0 itself makes, never through the hooked FUN_14076B9F0,
// so the page's own ask does not reach that observer), so that no music of
// ours plays over the start logos (Scaleform pages, silent by the static map, BINK-MOVIES-NATIVE §5, INFERRED) and the title's switch
// starts m1 at the title; a page drawn again asks again. Without both hooks (the crackle's flag, a refused hook) the title's request
// cannot be told from the page's: the page does not ask (the second step review's M1), and the page is silent, its fire's sound
// needing the same hooks (StartSound).
// I-0152 (Thomas, 2026-12-18 13:40: « Pour la musique utilisée, je propose la deuxième de Firelink Shrine »): the page plays
// m400100001 of Firelink Shrine's bank fdp_sm40 (its two musics there m400100000 and m400100001, INFERRED by their names; « the
// second » his pick by ear, 2026-12-19: « C'est m400100001 »), m1 above only when that bank cannot be had. The bank is a map's, not loaded at the title: the page
// has it loaded through the game's own bank load FUN_140E7A0C0 on the bank registry [144799FA8], with the name and path and the two
// flags the map's sound loader FUN_140E7F5B0 gives a map's « sm » bank (0, 1; read in Thomas's Ghidra 2026-12-18), as soon as the
// sound system is ready, the boot's main banks fdp_main and fdp_smain are in the registry and the game's own boot wait answers done for its six (the step review's M2: the
// map loader runs only after the boot's FUN_140E7FB30 load and FUN_140E7F260 wait; FUN_140E7A0B0 answers done for an absent node, so
// presence is checked apart) and the registry, the task manager [14489F348] (which FUN_140E7A970 asks for) and the resource manager
// [1447559C8] (the load task's, INFERRED from the bank research of 2026-12-18) are made; the load is
// asynchronous and idempotent (a bank already in the registry's map, keyed by the file name of the path argument, the name argument only
// tested for null, is not loaded twice: FUN_140E7A0C0), so the game's own load of
// Firelink later finds it there. Its state read as the game's own wait FUN_140E7F260 reads its banks': the node found by name
// (FUN_140E7A050), its task +0x70, done at +0x142 (FUN_140E7A0B0), the bank's file loaded at +0x17B (FUN_140E7C8F0); a node without its
// task (when +0x70 goes null is not read) is not taken for loaded (the step review's M3): m1 then. The bank is
// released from the title's own step before any map is asked for, or kept for the session when the title is left first (TitleStep below).
// While the page plays its music, a switch of the game's own (the title's m1) is held (title_crackle::ObserveSwitchBgm through
// HoldTitle) and made at the page's end in place of the stop (dropped by a stop of the game's own or a switch let through, which asks
// for the page's own music and so ends its ownership): one cut from Firelink into the title's music, the title's crackle
// then started by its usual Resume.
namespace page_music {
constexpr wchar_t kBank[]=L"fdp_sm40",kBankPath[]=L"sndmap:/fdp_sm40";
constexpr int32_t kMusic=400100001,kTitle=1;
bool asked{},said{},waited{},bank_asked{};uint64_t next{},asked_at{},first{},bank_at{};std::atomic<bool> bank_mine{},ended{};
const char* bank_row="none";
const char* wait_row="short page";const char* chosen="none";
std::atomic<int32_t> music{},held{-1};std::atomic<uintptr_t> held_sound{};std::atomic<bool> owned{};
// The final review's M2 (I-0151): the music asked only once the page has been drawn 3 s; the bank waited for 15 s at most.
constexpr uint64_t kWaitMs=3000,kBankMs=15000;
float Shown(float v) noexcept {return std::isfinite(v) && v>=-1.f && v<=100.f?v:-1.f;}   // the second step review's L2: a bounded row
enum class Bank {absent,loading,loaded,failed,untasked};
Bank BankState(const wchar_t* name=kBank) noexcept {
    uintptr_t registry{},task{};uint8_t done{},loaded{};if(!Read(image+0x4799FA8,&registry,8) || !registry)return Bank::absent;
    const uintptr_t node=reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t,const wchar_t*)>(image+0xE7A050)(registry,name);
    if(!node)return Bank::absent;if(!Read(node+0x70,&task,8))return Bank::absent;if(!task)return Bank::untasked;
    if(!Read(task+0x142,&done,1) || !done)return Bank::loading;
    return Read(task+0x17B,&loaded,1) && loaded==1?Bank::loaded:Bank::failed;}
const char* Name(Bank b) noexcept {
    switch(b){case Bank::absent:return "absent";case Bank::loading:return "loading";case Bank::loaded:return "loaded";case Bank::failed:return "failed";default:return "untasked";}}
// The bank asked once a run, when the sound system, the registry, the task and resource managers are made and the boot banks done;
// nothing if the game has it already.
// The second step review's M1: the game's own boot wait FUN_140E7F260 (its six banks, the DLCs' included, done or absent) once its two
// main nodes are in the registry (the DLCs' inserted around them in the same boot call FUN_140E7FB30).
bool BootDone() noexcept {
    if(BankState(L"fdp_main")==Bank::absent || BankState(L"fdp_smain")==Bank::absent)return false;
    return reinterpret_cast<uint8_t(__fastcall*)()>(image+0xE7F260)()!=0;}
void AskBank() noexcept {
    if(bank_asked)return;uintptr_t registry{},tasks{},files{};
    if(!title_crackle::SoundReady() || !Read(image+0x4799FA8,&registry,8) || !registry || !Read(image+0x489F348,&tasks,8) || !tasks
        || !Read(image+0x47559C8,&files,8) || !files || !BootDone())return;
    bank_asked=true;bank_at=GetTickCount64();const Bank before=BankState();bank_row=before==Bank::absent?"asked":"present";bank_mine.store(before==Bank::absent);
    if(bank_mine.load())reinterpret_cast<void(__fastcall*)(uintptr_t,const wchar_t*,const wchar_t*,uint8_t,uint8_t)>(image+0xE7A0C0)(registry,kBank,kBankPath,0,1);
    // The final review's M2: the thread asking, against the hold row's (the game's own music switch, from its title flow).
    char row[128]{};_snprintf_s(row,_TRUNCATE,"{\"event\":\"native_precompile_bank\",\"%s\":true,\"thread\":%lu}\n",bank_row,GetCurrentThreadId());Log(row);}
// The final review's M3: a bank the page loaded is released through the game's own unload (FUN_140E7A050 then FUN_140E7A230, as the
// map unloader FUN_140E7FE20 releases a map's), so that a failed load never blocks the game's own load of Firelink (FUN_140E7A0C0
// loads only a node it has just inserted) and a loaded one does not stay resident (19.4 MB on disk; streamed or not, not read) through
// play. The registry counts references (the step review of 23d453187's H1, read in Thomas's Ghidra: FUN_1423562A0 adds one at the
// node's +0x58 on every insert or find, FUN_1423563D0 takes one and frees the node only at zero), so the page drops only its own: a
// map that took the node keeps it. The drop is made from the title's own step (TitleStep, vtable 28651B0: its run 90A4A0, observed in
// 16 ObserveTitleStepRunA, set with the crackle's hooks in 22_setup, without which the page asks nothing), before its run, only in its
// title state 9 (its table FUN_140909AC0): the step leaves for the game through state 3 (FUN_14090AA10: New Game's map, m40, then
// state 4; INFERRED its route) or state 4 (FUN_14090B6F0: its child at +0x90 given the map stored at +0x78 through FUN_1408E90D0, whose body is not read: its load INFERRED),
// then state 5, which waits for it while the map loads and play runs (run i152-f5-nohold: 9, 4, 5, then the loading screen and play),
// so no map's load is asked by the step yet at a state-9 frame before its run (what moves 9 to 3 or 4 on a confirm is not read; the
// Load Game list's and New Game's not run: INFERRED for them; state 10 is the game quitting (the step reviews of 367a967d1 to 54a74c13a), through the main loop's quit flag
// [14489D5B8]; the new-game mode [14478D868] is no witness: the title's own music start FUN_140ADA260 writes 1, New Game's
// FUN_140AE9070 3). Run i152-f14-hold: the release at state 9 once the page's Firelink instance had faded. Once the step has been
// seen in 3, 4 or 5 with the page's reference still held, it is kept for the session (the step review of 13553db78's M1: the step
// comes back to 9 after play, through 1: 5 to 1 read, 1 to 9 not, and a map's own unload may still run then, not read), with one row. The step's
// thread is the page's (the menu rows' stacks through the step, thread ids of runs f6, f8 and f10). Only once the compilation screen is over
// for good (precompile_screen_over: never drawn again, so Start no longer runs; the step review of 0a039138e's M1, L1) and the page's
// last Stop has copied its handle, the bank's load not running (failed and a node without its task dropped too: the page does not
// take those for loaded, and the game's own load then finds no node of the page's (which function loads a map's « sm » bank in play,
// and with which flags, is not read: FUN_140E7F5B0, detoured in runs i152-f10 and -nobank10, never ran there, but those runs quit at the title); the game's test FUN_140E7A0B0, through
// FUN_140E7AA20, calls a taskless node done; what clears +0x70 is not read: should a loaded bank lose its task, it is still the page's
// to drop) and the page's Firelink instance silent (its handle copied at the end of the page's drawing, FUN_141A29BB0, a query; the
// sound system's invalid pair, false at once, when the page did not play Firelink's music). One row each time the reason it waits
// changes, and one the first time the step is seen in 3, 4 or 5 while it still holds the reference: kept then for the session (its rate not measured: the bank was done by the page's choice in every held run; a map's
// unload possibly still running then is not read, its step review's L1).
std::atomic<uint64_t> page_handle{};
// `why`: the reason it waits, for the row; null when there is nothing of the page's to release.
bool Release(int32_t title_state,const char*& why) noexcept {
    why=nullptr;if(!bank_mine.load())return false;if(!precompile_screen_over.load() || !ended.load()){why="page";return false;}const Bank bank=BankState();
    if(bank==Bank::loading){why="loading";return false;}
    uint32_t handle[2]{};const uint64_t copied=page_handle.load();std::memcpy(handle,&copied,8);
    if(reinterpret_cast<bool(__fastcall*)(uint32_t*)>(image+0x1A29BB0)(handle)){why="playing";return false;}
    uintptr_t registry{};if(!Read(image+0x4799FA8,&registry,8) || !registry){why="registry";return false;}
    bank_mine.store(false);int32_t refs{-1};
    const uintptr_t node=reinterpret_cast<uintptr_t(__fastcall*)(uintptr_t,const wchar_t*)>(image+0xE7A050)(registry,kBank);
    if(node){Read(node+0x58,&refs,4);reinterpret_cast<void(__fastcall*)(uintptr_t,uintptr_t)>(image+0xE7A230)(registry,node);}
    char row[224]{};_snprintf_s(row,_TRUNCATE,"{\"event\":\"native_precompile_bank\",\"released\":%s,\"title_state\":%d,\"references_before\":%d,\"was\":\"%s\",\"state_after\":\"%s\",\"thread\":%lu}\n",
        node?"true":"false",title_state,refs,Name(bank),Name(BankState()),GetCurrentThreadId());Log(row);return true;}
// From 16 ObserveTitleStepRunA, before the step's run, on its thread (not after it: whether the step can be freed inside its own run is
// not read, the step review of 1d87f1d3a's M2).
const char* waited_for{};bool carried{};   // the title step's thread only
void TitleStep(uintptr_t step) noexcept {
    if(!bank_mine.load())return;int32_t state{-1};if(!Read(step+0x10,&state,4) || state<0)return;
    if(state>=3 && state<=5){if(!carried){carried=true;char row[128]{};_snprintf_s(row,_TRUNCATE,"{\"event\":\"native_precompile_bank\",\"carried_into_play\":\"%s\",\"thread\":%lu}\n",waited_for?waited_for:"unseen",GetCurrentThreadId());Log(row);}return;}
    if(state!=9 || carried)return;const char* why{};if(Release(state,why) || !why || why==waited_for)return;waited_for=why;   // its L2: each leaving has its row
    char row[128]{};_snprintf_s(row,_TRUNCATE,"{\"event\":\"native_precompile_bank\",\"waits\":\"%s\",\"title_state\":%d,\"thread\":%lu}\n",why,state,GetCurrentThreadId());Log(row);}
// From title_crackle::ObserveSwitchBgm: a switch of the game's own held while the page plays Firelink's music (not while it plays m1,
// the final review's M4: then as in I-0151; nor one asking for the page's own music, which the switch leaves alone while its handle
// plays and restarts otherwise); made at Stop (the step review's L2). One row a hold, with its thread (the final review's M2).
bool HoldTitle(uintptr_t sound,int32_t id) noexcept {
    const int32_t playing=music.load();if(!owned.load() || !title_crackle::PageUp() || id==playing || playing==kTitle)return false;
    held_sound.store(sound);const int32_t was=held.exchange(id);   // the step review of d6ab72cd3's L4: an overwritten hold has its row
    if(was>=0){char gone[96]{};_snprintf_s(gone,_TRUNCATE,"{\"event\":\"native_precompile_music_hold\",\"replaced\":%d}\n",was);Log(gone);}
    char row[128]{};_snprintf_s(row,_TRUNCATE,"{\"event\":\"native_precompile_music_hold\",\"held\":%d,\"thread\":%lu}\n",id,GetCurrentThreadId());Log(row);return true;}
void DropHeld() noexcept {const int32_t was=held.exchange(-1);if(was>=0){char row[96]{};_snprintf_s(row,_TRUNCATE,"{\"event\":\"native_precompile_music_hold\",\"dropped\":%d}\n",was);Log(row);}}
// The second step review's M2 and L1: a switch the page let through (the music the page plays) is the game's last request: a switch
// held before it dropped, and the music no longer the page's to stop.
void PassedThrough(int32_t id) noexcept {if(!title_crackle::PageUp() || !owned.load())return;DropHeld();if(id==music.load())owned.store(false);}
void Report(uint64_t now) noexcept {
    if(said || !asked)return;said=true;
    uintptr_t sound{},module{};int32_t current{-1};bool playing{};float volume[2]{-1.f,-1.f};
    if(Read(image+0x4763868,&sound,8) && sound && Read(sound+0x10,&current,4))playing=reinterpret_cast<bool(__fastcall*)(uintptr_t)>(image+0x1A29BB0)(sound+0x1DC);
    if(Read(image+0x4769290,&module,8) && module)Read(module+0x15C,volume,8);
    char row[320]{};_snprintf_s(row,_TRUNCATE,"{\"event\":\"native_precompile_music\",\"music\":%d,\"bank\":\"%s\",\"bank_after_ms\":%lld,\"bank_state\":\"%s\",\"chosen_after_ms\":%lld,\"thread\":%lu,\"game_music\":%d,\"playing\":%s,\"owned\":%s,\"music_volume\":%.3f,\"music_volume_target\":%.3f,\"after_ms\":%llu}\n",
        music.load(),bank_row,(long long)(bank_at?(long long)bank_at-(long long)first:-1),chosen,(long long)asked_at-(long long)first,GetCurrentThreadId(),current,playing?"true":"false",owned.load()?"true":"false",Shown(volume[0]),Shown(volume[1]),(unsigned long long)(now-asked_at));Log(row);}
void Start() noexcept {
    if(said)return;const uint64_t now=GetTickCount64();if(now<next)return;next=now+250;
    static const bool off=ModuleFlag(L"no-precompile-music.flag");if(off){said=true;return;}
    if(asked){if(now>=asked_at+1000)Report(now);return;}
    if(!title_crackle::switch_bgm_original || !bgm_stop_original){said=true;Log("{\"event\":\"native_precompile_music\",\"asked\":false,\"reason\":\"hooks\"}\n");return;}
    if(!first)first=now;ended.store(false);AskBank();if(now<first+kWaitMs)return;
    waited=true;wait_row="sound not ready";
    uintptr_t sound{};if(!title_crackle::SoundReady() || !Read(image+0x4763868,&sound,8) || !sound)return;
    // The final review's M4: m1 waits for the bank only while its load runs (15 s at most); a bank not asked (the boot banks or the
    // managers not ready) leaves m1 at 3 s, as in I-0151. The state at the choice in the row (its L2).
    const Bank bank=bank_asked?BankState():Bank::absent;if(bank==Bank::loading && now<first+kBankMs){wait_row="bank not ready";return;}
    const int32_t id=bank==Bank::loaded?kMusic:kTitle;chosen=bank_asked?Name(bank):"not asked";
    // As in I-0151: m1 already asked for by the game (+0x10 at 1, playing or not) is the game's own, left alone; an unread +0x10 is
    // not owned either.
    int32_t current{-1};const bool mine=Read(sound+0x10,&current,4) && current!=kTitle && current!=id;
    if(mine){music.store(id);title_crackle::switch_bgm_original(sound,id);owned.store(true);}asked=true;asked_at=now;}   // the step review's L4
void Stop() noexcept {
    const bool seen=first!=0;const uint64_t drawing_first=first;const char* why=waited?wait_row:"short page";   // the step review's M1: why nothing was asked
    // The page's instance, before its stop or switch (the step review of 23d453187's M1 and M2): copied at a drawing's first Stop only
    // (later ones, the lost overlay's every frame, find the page ended; a page drawn again copies its own) and only Firelink's (an m1 left to the title is not the bank's); the
    // sound system's invalid pair otherwise.
    if(bank_mine.load() && !ended.load()){uint64_t handle{};Read(image+0x4932300,&handle,8);uintptr_t object{};
        if(owned.load() && music.load()==kMusic && Read(image+0x4763868,&object,8) && object)Read(object+0x1DC,&handle,8);
        page_handle.store(handle);ended.store(true);}
    if(!asked){first=0;waited=false;held.store(-1);if(seen && !said){char row[192]{};_snprintf_s(row,_TRUNCATE,"{\"event\":\"native_precompile_music\",\"asked\":false,\"reason\":\"%s\",\"bank\":\"%s\",\"bank_after_ms\":%lld}\n",
        why,bank_row,bank_at?(long long)bank_at-(long long)drawing_first:-1ll);Log(row);}return;}
    Report(GetTickCount64());first=0;waited=false;   // the final review's L1: the row before the drawing's start is cleared
    const int32_t id=music.exchange(0),hold=held.exchange(-1);const bool mine=owned.exchange(false);const uintptr_t given=held_sound.exchange(0);
    uintptr_t sound{};int32_t current{-1};const bool found=Read(image+0x4763868,&sound,8) && sound && Read(sound+0x10,&current,4);
    const bool title=title_crackle::TitleAskedUnderPage();
    // A held switch made now (the game's own, swallowed under the page); otherwise the page's own music stopped unless the title asked
    // for it under the page (m1, as in I-0151) or it is no longer the current one (the third step review's L1).
    const bool made=hold>=0 && (given || found),stop=!made && mine && !(title && id==kTitle) && found && current==id;
    char row[200]{};_snprintf_s(row,_TRUNCATE,"{\"event\":\"native_precompile_music_end\",\"music\":%d,\"title_asked\":%s,\"owned\":%s,\"held\":%d,\"switched\":%s,\"stopped\":%s}\n",
        id,title?"true":"false",mine?"true":"false",hold,made?"true":"false",stop?"true":"false");Log(row);
    // The final review's L5: the current object when it reads, the one the game gave otherwise.
    if(made)title_crackle::switch_bgm_original(found?sound:given,hold);else if(stop)bgm_stop_original();
    asked=said=false;}
}
// I-0132 R12h's second tranche (Thomas, 2026-11-12 10:36-10:47: the page's background, « rendre l'image vivante »): the precompile
// page over a picture of Thomas's (a kneeling knight, his sword planted in a fire at its foot, a cathedral at the right), brought to
// life: a glow where the sword enters the fire, embers rising from it and from the cape, ash and dust in the air, fog in layers, the
// tattered cape and the picture's own fire waving, one wind for all of them (blowing to the left, as the picture's cape and debris
// do), and the fire's sound while the page is up (since the fifth tranche the game's own bonfire event, title_crackle::StartFromPage).
// I-0151 (Thomas, 2026-12-16 02:17, of the drawn flames: « Non enlève les »): the fire drawn over the picture's own (R12h's tongues
// and their s02000 smoke) is gone, the picture's painted fire left to wave alone.
// The picture: rekindled-precompile-bg.png beside the module (Thomas's, made with an image AI, his second since 2026-12-18; in the repository since I-0151,
// native/frame/assets, placed there by Build-GameBootstrap and copied by the launchers with the module); decoded once by WIC on a thread
// of its own from the page's first shown frame, faded in once ready, scaled to the lines the output will show of it (no mips: no
// shimmer); without it the page stays black and draws none of this.
// Every place is in the picture's own coordinates (0 to 1 across and down) and follows it as it is laid over the output (covering it,
// cropped at the sides or top and bottom, a slow push in of 4 % over a minute). The particles are simulated on the engine thread
// from the frame's time step (at most 0.1 s), deterministic (an LCG). no-precompile-background.flag: the black page of R12h's first
// tranche; no-precompile-sound.flag: no sound under the page (neither the music nor the fire's); no-precompile-music.flag: the fire's
// sound alone (page_music).
namespace page_fx {
constexpr uint64_t kBackgroundId=0x52454B3042470001ull,kDotId=0x52454B3044540001ull,kCloudId=0x52454B30434C0001ull;
uint32_t seed=0x6B1D53A9u;
float Random() noexcept {seed=seed*1664525u+1013904223u;return float(seed>>8)/16777216.f;}
float Lattice(int x,int y,uint32_t salt) noexcept {uint32_t h=uint32_t(x)*0x8DA6B343u^uint32_t(y)*0xD8163841u^salt*0xCB1AB31Fu;h^=h>>13;h*=0x5BD1E995u;h^=h>>15;return float(h&0xFFFFu)/65535.f;}
float Noise(float x,float y,uint32_t salt) noexcept {const int ix=int(std::floor(x)),iy=int(std::floor(y));const float fx=x-float(ix),fy=y-float(iy);
    const float sx=fx*fx*(3.f-2.f*fx),sy=fy*fy*(3.f-2.f*fy);
    const float a=Lattice(ix,iy,salt),b=Lattice(ix+1,iy,salt),c=Lattice(ix,iy+1,salt),d=Lattice(ix+1,iy+1,salt);
    return a+(b-a)*sx+(c-a)*sy+(a-b-c+d)*sx*sy;}
float Smooth(float e0,float e1,float x) noexcept {const float t=std::clamp((x-e0)/(e1-e0),0.f,1.f);return t*t*(3.f-2.f*t);}
// The images made once: a soft dot (embers, glows, dust, ash) and a
// cloud (a radial falloff broken by value noise).
ov::Image Coverage(uint64_t id,uint32_t w,uint32_t h,const auto& value){
    auto bytes=std::make_shared<std::vector<uint8_t>>(size_t(w)*h);
    for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w;++x)(*bytes)[size_t(y)*w+x]=uint8_t(std::lround(255.f*std::clamp(value((float(x)+0.5f)/float(w),(float(y)+0.5f)/float(h)),0.f,1.f)));
    return ov::Image{id,1,w,h,ov::Format::Coverage8,std::move(bytes)};}
const ov::Image& Dot(){static const ov::Image picture=Coverage(kDotId,32,32,[](float u,float v){const float dx=u*2.f-1.f,dy=v*2.f-1.f;return std::exp(-(dx*dx+dy*dy)*4.f)-0.018f;});return picture;}
const ov::Image& Cloud(){static const ov::Image picture=Coverage(kCloudId,128,128,[](float u,float v){const float dx=u*2.f-1.f,dy=v*2.f-1.f;
        const float falloff=std::clamp(1.f-std::sqrt(dx*dx+dy*dy),0.f,1.f),noise=0.5f*Noise(u*4.f,v*4.f,11)+0.3f*Noise(u*8.f,v*8.f,12)+0.2f*Noise(u*16.f,v*16.f,13);
        return falloff*falloff*(0.35f+0.9f*noise)-0.05f;});return picture;}
// The picture, decoded on a thread of its own.
std::mutex background_lock;std::shared_ptr<const ov::Image> background;bool released{};std::atomic<int> background_state{};   // 0 not asked, 1 asked
// The step review of 0381eaad8's M4: the layers below (the glows, the fire's and the cape's waves, the embers' sources) are placed for
// one picture, Thomas's, known by its file's FNV-1a 64 (the repository's native/frame/assets/rekindled-precompile-bg.png, blob 00b93409);
// any other picture, of whatever shape, gets the wind's layers alone (fog, ash, dust, embers from the ground).
constexpr uint64_t kPlacedPicture=0x85b185ba1130c60cull;std::atomic<bool> background_placed{};
// The second step review's L2, L3: the file read once (at most 64 MB), its bytes hashed and decoded, so the hash is the drawn picture's.
bool ReadPicture(const std::wstring& path,std::vector<uint8_t>& bytes){
    HANDLE file=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_SEQUENTIAL_SCAN,nullptr);if(file==INVALID_HANDLE_VALUE)return false;
    const std::unique_ptr<void,decltype(&CloseHandle)> closer(file,&CloseHandle);   // the final review's L3: closed on a throw too
    LARGE_INTEGER size{};DWORD got{};const bool sized=GetFileSizeEx(file,&size) && size.QuadPart>0 && size.QuadPart<=(64ll<<20);
    if(sized)bytes.resize(size_t(size.QuadPart));
    return sized && ReadFile(file,bytes.data(),DWORD(bytes.size()),&got,nullptr) && got==bytes.size();}
uint64_t Fnv(const std::vector<uint8_t>& bytes) noexcept {uint64_t h=0xcbf29ce484222325ull;for(const uint8_t b:bytes)h=(h^b)*0x100000001b3ull;return h;}
bool Decode(std::vector<uint8_t>& file,uint32_t screen_w,uint32_t screen_h,std::vector<uint8_t>& rgba,uint32_t& width,uint32_t& height){
    const HRESULT co=CoInitializeEx(nullptr,COINIT_MULTITHREADED);bool ok=false;
    {Microsoft::WRL::ComPtr<IWICImagingFactory> factory;Microsoft::WRL::ComPtr<IWICStream> stream;Microsoft::WRL::ComPtr<IWICBitmapDecoder> decoder;
        Microsoft::WRL::ComPtr<IWICBitmapFrameDecode> frame;Microsoft::WRL::ComPtr<IWICBitmapScaler> scaler;Microsoft::WRL::ComPtr<IWICFormatConverter> converter;UINT w{},h{};
        // I-0151's security review, L-b: Windows' own PNG decoder (its class), not one chosen by sniffing the file among every codec installed.
        if(SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory))) &&
           SUCCEEDED(factory->CreateStream(&stream)) && SUCCEEDED(stream->InitializeFromMemory(file.data(),DWORD(file.size()))) &&
           SUCCEEDED(CoCreateInstance(CLSID_WICPngDecoder,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&decoder))) &&
           SUCCEEDED(decoder->Initialize(stream.Get(),WICDecodeMetadataCacheOnDemand)) &&
           SUCCEEDED(decoder->GetFrame(0,&frame)) && SUCCEEDED(frame->GetSize(&w,&h)) && w && h && w<=16384 && h<=16384){
            IWICBitmapSource* source=frame.Get();
            // The lines the page will show of it: covering the output, pushed in by 4 % (Draw), a little margin.
            const UINT lines=UINT(std::ceil(double(screen_h)*1.05*(std::max)(1.0,(double(screen_w)/double(screen_h))/(double(w)/double(h)))));
            if(lines>=16 && h>lines){const UINT sw=(std::max)(1u,UINT(std::lround(double(w)*lines/h)));
                if(SUCCEEDED(factory->CreateBitmapScaler(&scaler)) && SUCCEEDED(scaler->Initialize(frame.Get(),sw,lines,WICBitmapInterpolationModeFant))){source=scaler.Get();w=sw;h=lines;}}
            if(w<=8192 && h<=8192 && SUCCEEDED(factory->CreateFormatConverter(&converter)) &&   // the step review's L1: ov::Valid's limits
               SUCCEEDED(converter->Initialize(source,GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0.,WICBitmapPaletteTypeCustom))){
                rgba.resize(size_t(w)*h*4);ok=SUCCEEDED(converter->CopyPixels(nullptr,w*4,UINT(rgba.size()),rgba.data()));width=w;height=h;}}}
    if(SUCCEEDED(co))CoUninitialize();
    return ok;}
std::wstring BackgroundPath(){
    const auto beside=ModuleSibling(L"rekindled-precompile-bg.png");return !beside.empty() && GetFileAttributesW(beside.c_str())!=INVALID_FILE_ATTRIBUTES?beside:std::wstring{};}
void StartBackground(uint32_t screen_w,uint32_t screen_h){
    int expected=0;if(!background_state.compare_exchange_strong(expected,1))return;
    std::thread([screen_w,screen_h]{try{   // the step review's L2: nothing thrown out of the thread (std::terminate)
        LARGE_INTEGER t0{},t1{},f{};QueryPerformanceCounter(&t0);QueryPerformanceFrequency(&f);
        const auto path=BackgroundPath();std::vector<uint8_t> file,rgba;uint32_t w{},h{};const bool ok=!path.empty() && ReadPicture(path,file) && Decode(file,screen_w,screen_h,rgba,w,h);
        if(ok)background_placed=Fnv(file)==kPlacedPicture;file.clear();file.shrink_to_fit();
        if(ok){auto picture=std::make_shared<ov::Image>();picture->identity=kBackgroundId;picture->version=1;picture->width=w;picture->height=h;picture->format=ov::Format::Rgba8;
            picture->bytes=std::make_shared<const std::vector<uint8_t>>(std::move(rgba));const std::lock_guard hold(background_lock);if(!released)background=std::move(picture);}   // the final review's L1
        QueryPerformanceCounter(&t1);char row[160]{};   // the picture's time alone (the third tranche's step review's L7)
        sprintf_s(row,"{\"event\":\"native_precompile_background\",\"found\":%s,\"decoded\":%s,\"placed\":%s,\"width\":%u,\"height\":%u,\"ms\":%.0f}\n",path.empty()?"false":"true",ok?"true":"false",background_placed.load()?"true":"false",w,h,
            double(t1.QuadPart-t0.QuadPart)*1000.0/double(f.QuadPart));Log(row);
        }
        catch(...){Log("{\"event\":\"native_precompile_background\",\"failed\":\"exception\"}\n");}}).detach();}
std::shared_ptr<const ov::Image> Background(){const std::lock_guard hold(background_lock);return background;}
// The page's end (the step review's M4): the sound stopped, the picture freed for the session.
void Release(){page_music::Stop();title_crackle::PageOver();const std::lock_guard hold(background_lock);released=true;background.reset();}
// The page's sound from its drawn frames: its music (Firelink's since I-0152, m1 without its bank; page_music) and its fire event (the fifth tranche). Lost:
// the music by page_music::Stop's rule, as at the page's end; the fire event whenever the page started it (StopFromPage), even when
// the title asked under the page, where the page's end (PageOver) leaves it to the title.
bool SoundOff() noexcept {static const bool off=ModuleFlag(L"no-precompile-sound.flag");return off;}
void StartSound(bool closing){if(SoundOff())return;if(!closing)page_music::Start();if(title_crackle_stop)title_crackle::StartFromPage();}   // the event only with its stop installed (22_setup: a crackle that could never stop)
void StopSound(){page_music::Stop();title_crackle::StopFromPage();}
// The particles and the fog.
struct Mote {float u{},v{},du{},dv{},life{},age{},size{},phase{},warm{};};
std::array<Mote,180> embers;std::array<Mote,140> ash;std::array<Mote,150> dust;
struct Bank {float u{},v{},size{},alpha{},speed{},turn{};};std::array<Bank,9> fog;bool seeded{};
// Where the sword enters the fire at its foot (Thomas's second picture, 2026-12-18: 0.660, 0.775, read on a gridded crop of it), and the
// ground's other glowing spots (its left embers, the fire's right side).
constexpr float kFireU=0.660f,kFireV=0.775f;
constexpr std::array<std::array<float,3>,4> kGlows{{{0.660f,0.780f,1.f},{0.207f,0.733f,0.45f},{0.110f,0.790f,0.35f},{0.705f,0.790f,0.5f}}};
bool placed_layers{};   // Draw: the picture is Thomas's (the second step review's L1: the embers' fire and cape sources only then)
float CapeFoot(float u) noexcept {return 0.585f+0.095f*Smooth(0.14f,0.24f,u);}   // the cape's foot (Draw), its seam embers above it
void SpawnEmber(Mote& m,bool anywhere){
    const float pick=placed_layers?Random():0.9f;
    if(pick<0.62f){m.u=kFireU-0.04f+Random()*0.125f;m.v=kFireV+0.01f-Random()*0.02f;}          // from the fire
    else if(pick<0.82f){m.u=0.14f+Random()*0.22f;m.v=(std::min)(0.48f-0.62f*m.u+Random()*0.25f,CapeFoot(m.u)-0.07f);}   // from the cape's glowing seams (inside its band, below)
    else{m.u=0.1f+Random()*0.7f;m.v=0.72f+Random()*0.1f;}                                        // from the ground
    m.du=-0.004f-0.01f*Random();m.dv=-(0.025f+0.07f*Random());m.life=2.5f+3.5f*Random();m.age=anywhere?Random()*m.life:0.f;
    m.size=1.0f+2.6f*Random();m.phase=6.2832f*Random();m.warm=Random();}
void SpawnAsh(Mote& m,bool anywhere){m.u=anywhere?Random():1.02f+0.05f*Random();m.v=anywhere?Random():Random()*0.9f;m.du=0;m.dv=0.006f+0.018f*Random();
    m.life=0;m.age=0;m.size=1.3f+3.f*Random();m.phase=6.2832f*Random();m.warm=Random();}
void SpawnDust(Mote& m){m.u=Random();m.v=Random();m.du=0;m.dv=0;m.life=0;m.age=0;m.size=0.6f+1.f*Random();m.phase=6.2832f*Random();m.warm=Random();}
void Seed(){
    for(auto& m:embers)SpawnEmber(m,true);for(auto& m:ash)SpawnAsh(m,true);for(auto& m:dust)SpawnDust(m);
    // Fog banks: three low over the rocks, three as a haze at mid height, three far away by the cathedral (smaller, paler).
    for(size_t i=0;i<fog.size();++i){auto& b=fog[i];const int band=int(i/3);
        b.u=Random()*1.4f-0.2f;b.v=band==0?0.84f+0.08f*Random():band==1?0.55f+0.15f*Random():0.42f+0.1f*Random();
        b.size=band==0?0.55f+0.3f*Random():band==1?0.45f+0.3f*Random():0.25f+0.15f*Random();
        b.alpha=band==0?0.16f+0.08f*Random():band==1?0.07f+0.05f*Random():0.08f+0.05f*Random();b.speed=band==2?0.4f:band==1?0.7f:1.f;b.turn=Random()<0.5f?0.f:1.f;
        if(band==2)b.u=0.6f+0.45f*Random();}
    seeded=true;}
// The wind: a steady push to the left with gusts (sums of slow sines), 1 its mean.
float Wind(float t) noexcept {return (std::max)(0.3f,1.f+0.35f*std::sin(0.37f*t)+0.25f*std::sin(0.91f*t+1.3f)+0.15f*std::sin(2.3f*t+0.4f));}
// Draws the living background into `frame` (its first quads), the page's `opacity` over everything; false without the picture.
bool Draw(ov::Frame& frame,uint32_t width,uint32_t height,float opacity){
    static const bool off=ModuleFlag(L"no-precompile-background.flag");if(off)return false;
    StartBackground(width,height);
    const auto picture=Background();if(!picture)return false;
    placed_layers=background_placed.load();   // before the first seeding (below)
    static LARGE_INTEGER start{},last{},frequency{};LARGE_INTEGER now{};QueryPerformanceCounter(&now);
    if(!start.QuadPart){QueryPerformanceFrequency(&frequency);start=last=now;}
    const float t=float(double(now.QuadPart-start.QuadPart)/double(frequency.QuadPart)),dt=std::clamp(float(double(now.QuadPart-last.QuadPart)/double(frequency.QuadPart)),0.f,0.1f);last=now;
    if(!seeded)Seed();
    const float wind=Wind(t);
    opacity*=(std::min)(1.f,t/0.4f);   // the step review's L3: the picture fades in over 0.4 s once decoded (after the page's own fade-in)
    frame.quads.reserve(frame.quads.size()+14300);   // the clamped tiles (5,625 and 7,200) and the other quads (about 670): about 13,500 at most
    // The picture covers the output, pushed in slowly (4 % over a minute, then held), centred.
    // The final review's L8: the glows, the cape's and the fire's waves are placed for Thomas's picture: drawn only on it
    // (background_placed, its file's hash); another picture gets the wind's layers alone (fog, ash, dust, embers).
    const bool placed=placed_layers;
    const float iw=float(picture->width),ih=float(picture->height),zoom=1.f+0.04f*(std::min)(1.f,t/60.f);
    const float scale=(std::max)(float(width)/iw,float(height)/ih)*zoom,dw=iw*scale,dh=ih*scale;
    const float x0=(float(width)-dw)*0.5f,y0=(float(height)-dh)*0.5f;
    const auto X=[&](float u){return x0+u*dw;};const auto Y=[&](float v){return y0+v*dh;};
    const float px=dh/1080.f;   // one pixel of a 1080-line picture, in output pixels
    const int32_t bg=int32_t(frame.images.size());frame.images.push_back(*picture);
    const int32_t dot=int32_t(frame.images.size());frame.images.push_back(Dot());
    const int32_t cloud=int32_t(frame.images.size());frame.images.push_back(Cloud());
    frame.quads.push_back({X(0),Y(0),X(1),Y(1),0,0,iw,ih,{1,1,1,opacity},bg});
    // The step review's L5: the moving tiles only while the picture is opaque (blended over it during a fade they showed as patches).
    const bool tiles=placed && opacity>=0.999f;
    // The cape: its region cut in tiles of about 14 output pixels, each sampling the picture a little aside (a wave travelling to the
    // left with the wind, strongest toward the left where the cloth hangs free, none where the cloth meets the shoulders, the body or the rocks), so its
    // edges match the picture where the field is zero.
    {const float u0=0.f,u1=0.36f,v0=0.19f,v1=0.68f;const int nx=tiles?std::clamp(int((X(u1)-X(u0))/14.f),8,75):0,ny=std::clamp(int((Y(v1)-Y(v0))/14.f),8,75);   // at most 5,625 tiles (the fire's wave the rest of the budget, M2)
        const float amplitude=0.010f*ih*(0.5f+0.5f*wind);   // texels (r12h-fx-page1: 0.0045 barely seen)
        for(int j=0;j<ny;++j)for(int i=0;i<nx;++i){
            const float ua=u0+(u1-u0)*float(i)/float(nx),ub=u0+(u1-u0)*float(i+1)/float(nx),va=v0+(v1-v0)*float(j)/float(ny),vb=v0+(v1-v0)*float(j+1)/float(ny);
            const float uc=(ua+ub)*0.5f,vc=(va+vb)*0.5f;
            // The step review of 0381eaad8's M1: the cape of Thomas's second picture is a band rising to the right, its top edge about
            // v = 0.42 - 0.62 u (the sky above it), its foot about v 0.68 (the ground and the left embers below), the belt and the
            // boulder from u 0.36 (read on gridded crops of the picture); none outside it.
            // The final review's M1: a grey mound under the cape's left part (u 0.04-0.16, v 0.59-0.68, a rock by its grain and outline)
            // kept out: the foot at 0.585 there, rising to 0.68 over u 0.14-0.24 and faded over 0.07 in v (the step review of 63fe2ebe0's M1:
            // a steeper rise tore the sky seen between the tatters at a tile's edge).
            const float top=0.42f-0.62f*uc,foot=CapeFoot(uc);
            const float weight=(1.f-Smooth(0.30f,0.36f,uc))*Smooth(top,top+0.06f,vc)*(1.f-Smooth(foot-0.07f,foot,vc))*(0.4f+0.6f*(1.f-uc/0.44f))*Smooth(0.f,0.05f,uc);   // L6: none at the edge (no smear)
            if(weight<=0.001f)continue;
            const float phase=6.2832f*(uc*2.6f+vc*1.2f)+t*2.0f,flutter=std::sin(phase)+0.35f*std::sin(phase*2.3f+1.7f+t*1.3f)+0.5f*std::sin(t*0.8f+uc*3.f);
            const float shift_u=amplitude*weight*flutter,shift_v=0.5f*amplitude*weight*std::sin(phase*0.8f+0.9f);
            frame.quads.push_back({X(ua),Y(va),X(ub),Y(vb),ua*iw+shift_u,va*ih+shift_v,ub*iw+shift_u,vb*ih+shift_v,{1,1,1,opacity},bg});}}
    // The heat haze above the fire (the step review's H1: drawn before the fog, the glows and the fire, which it hid): tiles of the
    // picture sampled a texel or two aside, rising quickly, strongest near the flames.
    // Thomas (12:43, « l'effet que t'as mis sur la cape, mets-le sur le feu de l'épée aussi »): the picture's own fire and sparks at the
    // sword's foot wave as the cape does, faster and rising, strongest on the flames, none from the logs' tops (v 0.76) down.
    {const float hu0=0.625f,hu1=0.74f,hv0=0.55f,hv1=0.77f;const int nx=tiles?std::clamp(int((X(hu1)-X(hu0))/7.f),4,60):0,ny=std::clamp(int((Y(hv1)-Y(hv0))/4.f),4,120);   // M2's budget, 7,200 at most; rows of 4 px to 4K, where the phase moves fastest (down, about 4 times faster than across: the second step review's M1; r12h-ff-fire1: 6 px steps showed on the blade's edge), columns of about 7
        const float amplitude=0.0022f*ih;   // the haze's; the flames' up to 2.5 times it (below)
        for(int j=0;j<ny;++j)for(int i=0;i<nx;++i){
            const float ua=hu0+(hu1-hu0)*float(i)/float(nx),ub=hu0+(hu1-hu0)*float(i+1)/float(nx),va=hv0+(hv1-hv0)*float(j)/float(ny),vb=hv0+(hv1-hv0)*float(j+1)/float(ny);
            const float uc=(ua+ub)*0.5f,vc=(va+vb)*0.5f;
            const float weight=Smooth(hu0,hu0+0.025f,uc)*(1.f-Smooth(hu1-0.025f,hu1,uc))*Smooth(hv0,hv0+0.1f,vc)*(1.f-Smooth(0.735f,0.76f,vc))*
                (1.f+1.5f*Smooth(0.64f,0.70f,vc));   // the step review of 0381eaad8's M2: the tongues (v 0.66-0.76), the logs below them still; up to 2.5 times on the flames (r12h-ff-fire1: four times broke the blade into steps)
            if(weight<=0.001f)continue;
            const float phase=6.2832f*vc*13.f+uc*38.f+t*2.f,flicker=std::sin(phase)+0.45f*std::sin(phase*2.1f+t*1.3f+1.1f);   // the cape's speed in time (Thomas, 13:12: « la même vitesse que pour la cape »)
            const float shift_u=amplitude*weight*flicker,shift_v=0.7f*amplitude*weight*std::sin(phase*1.3f+2.f);
            frame.quads.push_back({X(ua),Y(va),X(ub),Y(vb),ua*iw+shift_u,va*ih+shift_v,ub*iw+shift_u,vb*ih+shift_v,{1,1,1,opacity},bg});}}
    // The fog: banks drifting left with the wind (the far ones slower), coming back on the right.
    for(auto& b:fog){b.u-=0.02f*b.speed*wind*dt;if(b.u+b.size*0.9f<0.f)b.u=1.f+b.size*0.9f;
        const float half=b.size*0.5f,aspect=0.42f;const float a=1.6f*b.alpha*opacity*(0.85f+0.15f*std::sin(t*0.3f+b.u*5.f));
        const float uu0=b.turn*128.f,uu1=128.f-uu0;
        frame.quads.push_back({X(b.u-half),Y(b.v-half*aspect*dw/dh),X(b.u+half),Y(b.v+half*aspect*dw/dh),uu0,0,uu1,128,{0.62f,0.58f,0.52f,a},cloud});}
    // The glows: the fire's light on the logs and its right side, flickering; smaller at the ground's other embers.
    if(placed)for(const auto& g:kGlows){const float f=0.75f+0.25f*Noise(t*3.f+g[0]*40.f,g[1]*20.f,21)+0.1f*std::sin(t*11.f+g[0]*30.f);
        const float r=0.085f*g[2]*dh;
        frame.quads.push_back({X(g[0])-r*1.6f,Y(g[1])-r,X(g[0])+r*1.6f,Y(g[1])+r,0,0,32,32,{1.f,0.42f,0.12f,0.30f*g[2]*f*opacity},dot});}
    // The embers: rising, swaying, carried left by the wind, flickering, cooling and fading out.
    for(auto& m:embers){m.age+=dt;if(m.age>=m.life)SpawnEmber(m,false);
        m.phase+=dt*(2.f+m.warm*2.f);m.u+=(m.du-0.018f*wind)*dt+0.0006f*std::sin(m.phase);m.v+=m.dv*dt;
        if(m.v<-0.02f || m.u<-0.02f){SpawnEmber(m,false);continue;}
        const float k=m.age/m.life,a=opacity*Smooth(0.f,0.08f,k)*(1.f-Smooth(0.5f,1.f,k))*(0.6f+0.4f*std::sin(t*9.f+m.phase*3.f));
        if(a<=0.004f)continue;
        const float r=m.size*px*(1.f-0.5f*k),x=X(m.u),y=Y(m.v);const float g=0.35f+0.4f*m.warm*(1.f-k);
        const float trail=std::abs(m.dv)*dh*0.06f;   // a short streak below it along its rise (the eye's blur of a fast spark)
        frame.quads.push_back({x-r*4.f,y-r*4.f,x+r*4.f,y+r*4.f+trail,0,0,32,32,{1.f,g*0.8f,0.1f,a*0.35f},dot});
        frame.quads.push_back({x-r,y-r,x+r,y+r+trail,0,0,32,32,{1.f,g+0.25f,0.3f,a},dot});}
    // The ash: dark and pale flakes blown left, falling slowly, tumbling (their size breathing).
    for(auto& m:ash){m.phase+=dt*(1.5f+m.warm*2.f);m.u-=(0.045f+0.035f*m.warm)*wind*dt;m.v+=m.dv*dt+0.0008f*std::sin(m.phase*0.7f);
        if(m.u<-0.02f || m.v>1.02f)SpawnAsh(m,false);
        const float tumble=0.55f+0.45f*std::abs(std::sin(m.phase)),r=m.size*px,x=X(m.u),y=Y(m.v),grey=m.warm<0.6f?0.18f+0.1f*m.warm:0.55f+0.15f*m.warm;
        frame.quads.push_back({x-r,y-r*tumble,x+r,y+r*tumble,0,0,32,32,{grey,grey*0.97f,grey*0.94f,(0.5f+0.35f*m.warm)*opacity},dot});}
    // The dust: faint motes wandering, carried a little by the wind, twinkling where the light catches them.
    for(auto& m:dust){m.phase+=dt*(0.5f+m.warm);
        m.u+=(0.006f*(Noise(m.phase*0.3f,m.v*7.f,41)-0.5f)-0.004f*wind)*dt;m.v+=0.004f*(Noise(m.u*7.f,m.phase*0.3f,42)-0.5f)*dt;
        if(m.u<0.f)m.u+=1.f;if(m.u>1.f)m.u-=1.f;if(m.v<0.f)m.v+=1.f;if(m.v>1.f)m.v-=1.f;
        const float a=opacity*(0.1f+0.22f*m.warm)*(0.5f+0.5f*std::sin(t*(1.f+m.warm*2.f)+m.phase*4.f));if(a<=0.004f)continue;
        const float r=m.size*px,x=X(m.u),y=Y(m.v);
        frame.quads.push_back({x-r,y-r,x+r,y+r,0,0,32,32,{0.95f,0.88f,0.74f,a},dot});}
    // The text's ground: the bottom darkened in bands (the bar and the text stay readable over the rocks).
    for(int i=0;i<10;++i){const float a=float(i)/10.f,b=float(i+1)/10.f,y0b=float(height)*(0.70f+0.30f*a),y1b=float(height)*(0.70f+0.30f*b);
        frame.quads.push_back({0,y0b,float(width),y1b,0,0,0,0,{0,0,0,opacity*0.62f*Smooth(0.f,1.f,(a+b)*0.5f)},-1});}
    return true;}
}
// I-0132 R12d, R12h: the precompile page. While the pipeline store's precompile (its list of earlier sessions' pipelines) or the
// native passes' warm-up (01_state.inc StartNativeWarm) runs, a page of its own over the whole picture (R12h, Thomas 2026-11-12 02:34,
// « une nouvelle page même »; R12d drew a line and a bar at the bottom right over the start logos and the title): black, at the
// bottom, centred (Thomas, 2026-11-12 10:06: « en bas de l'écran, toujours centré », the bar longer: 700 units, was 440; 10:45 « raccourcir un peu » the bar and the text from 840 and 34, 22, 17),
// « Compilation des shaders » in the titles' font, a bar DS3's rule colour over a dark track, the percentage, and one line saying when
// the step is long. Laid out in DS3's 1280x720 units scaled by the output height (D-0151). DS3's fonts once its menus loaded them (the
// bar alone before). Shown only while the work still runs 3 s after our first Step and 30 frames (the precompile and the warm-up
// start during Start, before it): the pilot's threshold for D-0273's « only when a compilation really happens », a warm start being
// over within about 1 s on this clock (r12d-pt2 1,028 ms; 0.2 to 1.3 s in R12h's runs; seconds, not frames alone, from the review
// of R12h's first draft, its L3); then held at least kPageMinS (no flash), faded in over kPageFadeInS and out over kPageFadeOutS once
// both are done. A page whose progress has not moved for kPageStallS closes anyway with a row (that draft review's M1: a store whose
// precompile never starts, Precompile without a device, or a compile that hangs would otherwise hold a black page for the session).
// The game boots behind it: R12e's title is built only once the page is over (Step, precompile_screen_over), so its word starts
// its intro after the page, on the title's first uncovered frame. One row when shown and one when over. While the page is up no
// input reaches the game (R12h's L7, Thomas 2026-11-12; 04 input_focus, no-precompile-input-block.flag for the A/B): its end's row
// counts the polls it held back.
struct Progress {uint64_t done{},total{};bool finished{};};
Progress PrecompileProgress() noexcept {
    const auto stats=Pipelines().Stats();Progress p;
    p.total=stats.precompile_total+native_warm_total.load(std::memory_order_relaxed);
    p.done=(std::min)(stats.precompiled+stats.precompile_failed,stats.precompile_total)+(std::min)(native_warm_done.load(std::memory_order_relaxed),native_warm_total.load(std::memory_order_relaxed));
    p.finished=stats.precompile_done && native_warm_finished.load(std::memory_order_relaxed);return p;}
// I-0132 R12h's sixth tranche (Thomas, 2026-11-12 20:12: the page in the game's other languages where the translation is sure, English
// otherwise): the page's words in each language a Steam PC build can run in (FONTS-LANGUAGES-NATIVE §1: thirteen ordinals of
// [14479BA10]; every other Steam language is filtered to engUS's 8), with the language's own two families (§2, MenuFont_01 and _02:
// the fonts[] slots above). The language is decided once, when both its families are read (the game loads them for the language it
// chose, so the ordinal read is the one the fonts follow) and every code of its words is in their chains; otherwise English, also after
// kPageWordsWaitS with its families still unread, and no words at all if English is not covered either. Until then no words are drawn
// (no language flipping on the page). One row names the choice and the first missing code.
struct PageWords {int32_t ordinal;const char* name;uint8_t primary,secondary;bool spaced_percent;const char* title;const char* note;};
constexpr PageWords kPageWords[]={   // the first entry English, the fallback
    {8,"engUS",2,0,false,
        "Compiling shaders",
        "This step is only long on the first launch and after a graphics driver update."},
    {2,"fraFR",1,0,true,
        "Compilation des shaders",
        "Cette \xC3\xA9tape n'est longue qu'au premier lancement et apr\xC3\xA8s une mise \xC3\xA0 jour du pilote graphique."},
    {3,"itaIT",1,0,false,
        "Compilazione degli shader",
        "Questo passaggio richiede molto tempo solo al primo avvio e dopo un aggiornamento del driver grafico."},
    {4,"deuDE",1,0,true,
        "Shader werden kompiliert",
        "Dieser Schritt dauert nur beim ersten Start und nach einem Grafiktreiber-Update l\xC3\xA4nger."},
    {5,"spaES",1,0,false,
        "Compilaci\xC3\xB3n de shaders",
        "Este paso solo tarda bastante en el primer inicio y tras actualizar el controlador gr\xC3\xA1" "fico."},
    {6,"spaAR",1,0,false,
        "Compilaci\xC3\xB3n de shaders",
        "Este paso solo tarda bastante en el primer inicio y tras actualizar el controlador gr\xC3\xA1" "fico."},
    {7,"porBR",1,0,false,
        "Compilando shaders",
        "Esta etapa s\xC3\xB3 demora na primeira execu\xC3\xA7\xC3\xA3o e ap\xC3\xB3s uma atualiza\xC3\xA7\xC3\xA3o do driver de v\xC3\xAD" "deo."},
    {10,"polPL",4,4,false,
        "Kompilowanie shader\xC3\xB3w",
        "Ten etap trwa d\xC5\x82ugo tylko przy pierwszym uruchomieniu i po aktualizacji sterownika karty graficznej."},
    {11,"rusRU",1,1,true,
        "\xD0\x9A\xD0\xBE\xD0\xBC\xD0\xBF\xD0\xB8\xD0\xBB\xD1\x8F\xD1\x86\xD0\xB8\xD1\x8F \xD1\x88\xD0\xB5\xD0\xB9\xD0\xB4\xD0\xB5\xD1\x80\xD0\xBE\xD0\xB2",
        "\xD0\xAD\xD1\x82\xD0\xBE\xD1\x82 \xD1\x8D\xD1\x82\xD0\xB0\xD0\xBF \xD0\xB4\xD0\xBE\xD0\xBB\xD0\xB3\xD0\xB8\xD0\xB9 \xD1\x82\xD0\xBE\xD0\xBB\xD1\x8C\xD0\xBA\xD0\xBE \xD0\xBF\xD1\x80\xD0\xB8 \xD0\xBF\xD0\xB5\xD1\x80\xD0\xB2\xD0\xBE\xD0\xBC \xD0\xB7\xD0\xB0\xD0\xBF\xD1\x83\xD1\x81\xD0\xBA\xD0\xB5 \xD0\xB8 \xD0\xBF\xD0\xBE\xD1\x81\xD0\xBB\xD0\xB5 \xD0\xBE\xD0\xB1\xD0\xBD\xD0\xBE\xD0\xB2\xD0\xBB\xD0\xB5\xD0\xBD\xD0\xB8\xD1\x8F \xD0\xB2\xD0\xB8\xD0\xB4\xD0\xB5\xD0\xBE\xD0\xB4\xD1\x80\xD0\xB0\xD0\xB9\xD0\xB2\xD0\xB5\xD1\x80\xD0\xB0."},
    {0,"jpnJP",2,3,false,
        "\xE3\x82\xB7\xE3\x82\xA7\xE3\x83\xBC\xE3\x83\x80\xE3\x83\xBC\xE3\x82\x92\xE3\x82\xB3\xE3\x83\xB3\xE3\x83\x91\xE3\x82\xA4\xE3\x83\xAB\xE4\xB8\xAD",
        "\xE3\x81\x93\xE3\x81\xAE\xE5\x87\xA6\xE7\x90\x86\xE3\x81\xAB\xE6\x99\x82\xE9\x96\x93\xE3\x81\x8C\xE3\x81\x8B\xE3\x81\x8B\xE3\x82\x8B\xE3\x81\xAE\xE3\x81\xAF\xE3\x80\x81\xE5\x88\x9D\xE5\x9B\x9E\xE8\xB5\xB7\xE5\x8B\x95\xE6\x99\x82\xE3\x81\xA8\xE3\x82\xB0\xE3\x83\xA9\xE3\x83\x95\xE3\x82\xA3\xE3\x83\x83\xE3\x82\xAF\xE3\x83\x89\xE3\x83\xA9\xE3\x82\xA4\xE3\x83\x90\xE3\x83\xBC\xE3\x81\xAE\xE6\x9B\xB4\xE6\x96\xB0\xE5\xBE\x8C\xE3\x81\xAE\xE3\x81\xBF\xE3\x81\xA7\xE3\x81\x99\xE3\x80\x82"},
    {20,"zhoCN",6,6,false,
        "\xE6\xAD\xA3\xE5\x9C\xA8\xE7\xBC\x96\xE8\xAF\x91\xE7\x9D\x80\xE8\x89\xB2\xE5\x99\xA8",
        "\xE6\xAD\xA4\xE6\xAD\xA5\xE9\xAA\xA4\xE4\xBB\x85\xE5\x9C\xA8\xE9\xA6\x96\xE6\xAC\xA1\xE5\x90\xAF\xE5\x8A\xA8\xE5\x92\x8C\xE6\x9B\xB4\xE6\x96\xB0\xE6\x98\xBE\xE5\x8D\xA1\xE9\xA9\xB1\xE5\x8A\xA8\xE7\xA8\x8B\xE5\xBA\x8F\xE5\x90\x8E\xE8\x80\x97\xE6\x97\xB6\xE8\xBE\x83\xE9\x95\xBF\xE3\x80\x82"},
    {18,"zhoTW",7,3,false,
        "\xE6\xAD\xA3\xE5\x9C\xA8\xE7\xB7\xA8\xE8\xAD\xAF\xE8\x91\x97\xE8\x89\xB2\xE5\x99\xA8",
        "\xE6\xAD\xA4\xE6\xAD\xA5\xE9\xA9\x9F\xE5\x83\x85\xE5\x9C\xA8\xE9\xA6\x96\xE6\xAC\xA1\xE5\x95\x9F\xE5\x8B\x95\xE5\x8F\x8A\xE6\x9B\xB4\xE6\x96\xB0\xE9\xA1\xAF\xE7\xA4\xBA\xE5\x8D\xA1\xE9\xA9\x85\xE5\x8B\x95\xE7\xA8\x8B\xE5\xBC\x8F\xE5\xBE\x8C\xE9\x9C\x80\xE8\xA6\x81\xE8\xBC\x83\xE9\x95\xB7\xE6\x99\x82\xE9\x96\x93\xE3\x80\x82"},
    {19,"korKR",5,5,false,
        "\xEC\x85\xB0\xEC\x9D\xB4\xEB\x8D\x94 \xEC\xBB\xB4\xED\x8C\x8C\xEC\x9D\xBC \xEC\xA4\x91",
        "\xEC\x9D\xB4 \xEB\x8B\xA8\xEA\xB3\x84\xEB\x8A\x94 \xEC\xB2\x98\xEC\x9D\x8C \xEC\x8B\xA4\xED\x96\x89\xED\x95\xA0 \xEB\x95\x8C\xEC\x99\x80 \xEA\xB7\xB8\xEB\x9E\x98\xED\x94\xBD \xEB\x93\x9C\xEB\x9D\xBC\xEC\x9D\xB4\xEB\xB2\x84\xEB\xA5\xBC \xEC\x97\x85\xEB\x8D\xB0\xEC\x9D\xB4\xED\x8A\xB8\xED\x95\x9C \xED\x9B\x84\xEC\x97\x90\xEB\xA7\x8C \xEC\x98\xA4\xEB\x9E\x98 \xEA\xB1\xB8\xEB\xA6\xBD\xEB\x8B\x88\xEB\x8B\xA4."},
};
constexpr float kPageWordsWaitS=10.f;
constexpr size_t kFontSlots=std::extent_v<decltype(fonts)>;
// The final review's L7: the slots' glyph and shadow identities (0x52454B00 + 2 i, + 1) stay below the menu pieces' 0x52454B10; every
// language names two slots that exist; one entry per ordinal.
static_assert(kFontSlots*2<=0x10,"font slot identities would reach the menu pieces'");
static_assert([]{for(const auto& w:kPageWords){if(w.primary>=kFontSlots || w.secondary>=kFontSlots)return false;
    for(const auto& v:kPageWords)if(&v!=&w && v.ordinal==w.ordinal)return false;}return true;}(),"kPageWords: a slot out of range or an ordinal twice");
// The first code of `text` no family of `chain` has (0 when every code is there).
uint32_t FirstMissing(ov::Chain chain,std::u32string_view text) noexcept {
    for(const auto cp:text){bool found{};for(auto* cache:chain)if(cache && cache->Font().Find(cp)){found=true;break;}if(!found)return cp;}
    return 0;}
// A chain for `words` drawn in the run's own families (`own`, the language the game chose): the body's family (MenuFont_01) first, then
// the other, then every other family read; the title's starts with the titles' family (MenuFont_02) only when that family alone has
// every code of the title (the step review's L1: Japanese's and Traditional Chinese's TsukuMinProSub is a 126 KB subset; a title half in
// it would mix two typefaces, or Japanese Han forms in Chinese). English as a fallback goes through the run's own families first too
// (the final review's L3).
using PageChainArray=std::array<ov::GlyphCache*,kFontSlots>;
PageChainArray PageChain(const PageWords& own,const PageWords& words,bool title){
    PageChainArray chain{};size_t n{};
    const auto add=[&](size_t i){if(fonts[i].cache && std::find(chain.begin(),chain.begin()+n,fonts[i].cache.get())==chain.begin()+n)chain[n++]=fonts[i].cache.get();};
    bool titles_first=false;
    if(title && fonts[own.secondary].cache){ov::GlyphCache* const one[]{fonts[own.secondary].cache.get()};titles_first=!FirstMissing(ov::Chain(one),ov::Utf8(words.title));}
    add(titles_first?own.secondary:own.primary);add(titles_first?own.primary:own.secondary);for(size_t i=0;i<kFontSlots;++i)add(i);
    return chain;}
// The page's words and their two chains, made once at the decision (the final review's L2: no typeface change after it, nothing rebuilt
// each frame); `drawn` false when not even English is covered (no words rather than a line with holes).
struct PageText {const PageWords* words{};PageChainArray title{},body{};bool drawn{};};
uint32_t FirstMissing(const PageWords& own,const PageWords& words){
    const auto title=PageChain(own,words,true),body=PageChain(own,words,false);
    if(const uint32_t cp=FirstMissing(ov::Chain(title),ov::Utf8(words.title)))return cp;
    if(const uint32_t cp=FirstMissing(ov::Chain(body),ov::Utf8(words.note)))return cp;
    return FirstMissing(ov::Chain(body),U"0123456789%");}
const PageText* PageLanguage(float shown_s){
    static PageText decided;static bool done{};if(done)return decided.drawn?&decided:nullptr;
    int32_t ordinal{-1};Read(image+0x479BA10,&ordinal,4);
    const PageWords* own=&kPageWords[0];for(const auto& words:kPageWords)if(words.ordinal==ordinal)own=&words;
    const bool read=fonts[own->primary].cache && fonts[own->secondary].cache;
    if(!read && shown_s<kPageWordsWaitS)return nullptr;
    const uint32_t missing=read?FirstMissing(*own,*own):0xFFFFFFFFu;const bool covered=read && !missing;
    const PageWords* words=covered?own:&kPageWords[0];
    const uint32_t english_missing=covered?0:FirstMissing(*own,kPageWords[0]);
    done=true;decided.words=words;decided.drawn=covered || !english_missing;
    decided.title=PageChain(*own,*words,true);decided.body=PageChain(*own,*words,false);
    char row[280]{};sprintf_s(row,"{\"event\":\"native_precompile_language\",\"ordinal\":%d,\"own\":\"%s\",\"families_read\":%s,\"covered\":%s,\"missing\":\"U+%04X\",\"words\":\"%s\",\"drawn\":%s,\"english_missing\":\"U+%04X\",\"after_s\":%.1f}\n",
        ordinal,own->name,read?"true":"false",covered?"true":"false",read?missing:0u,words->name,decided.drawn?"true":"false",english_missing,double(shown_s));Log(row);
    return decided.drawn?&decided:nullptr;}
constexpr float kPageAfterS=3.f,kPageMinS=1.5f,kPageFadeInS=0.25f,kPageFadeOutS=0.5f,kPageStallS=60.f;
// The overlay lost for the session (its failure kept, not the screen layer's alone: scene_pass_frame.cpp RecordOverlay; a device
// reopen clears it). One short string copied under the renderer's lock per page frame.
bool OverlayLost() {const auto failure=renderer.OverlayFailure();return !failure.empty() && failure.rfind("screen ",0)!=0 && failure.rfind("tint ",0)!=0;}
// True while the page is up (its frame given to the renderer), its fade-out included.
bool BuildPrecompileScreen(uint32_t width,uint32_t height) {
    if(precompile_screen_over)return false;
    static uint64_t frames{};static bool shown{},closing{};static LARGE_INTEGER started{},shown_at{},closed_at{},moved{};static uint64_t last_done{~uint64_t{}};
    LARGE_INTEGER now{},frequency{};QueryPerformanceCounter(&now);QueryPerformanceFrequency(&frequency);
    const auto since=[&](const LARGE_INTEGER& t){return float(double(now.QuadPart-t.QuadPart)/double(frequency.QuadPart));};
    if(!frames)started=now;++frames;
    auto p=PrecompileProgress();
    // precompile-screen-hold.flag (a test tool: its look shown to Thomas on a PC whose driver cache makes the precompile quick): the page
    // held 4800 frames (past the title's first seconds: 1800 ended before the title in r12d-screen1), its bar filling over them once the
    // precompile is done.
    static const bool hold=ModuleFlag(L"precompile-screen-hold.flag");
    if(hold && frames<4800){p.finished=false;if(PrecompileProgress().finished){p.total=4800;p.done=frames;}}
    const auto over=[&]{precompile_screen_over=true;input_focus::EndPageBlock();page_fx::Release();if(shown)renderer.SetOverlay(nullptr);char row[224]{};
        sprintf_s(row,"{\"event\":\"native_precompile_screen\",\"done\":true,\"shown\":%s,\"frames\":%llu,\"ms\":%.0f,\"shown_ms\":%.0f,\"pipelines\":%llu}\n",shown?"true":"false",
            (unsigned long long)frames,double(since(started))*1000.0,shown?double(since(shown_at))*1000.0:0.0,(unsigned long long)p.total);Log(row);
        // R12h's L7: the polls whose input the page held back (04 input_focus), when it was up.
        if(shown){char held[256]{};sprintf_s(held,"{\"event\":\"native_precompile_input\",\"blocked\":%s,\"keyboard\":%llu,\"mouse\":%llu,\"menu_mouse\":%llu,\"pad_polls\":%llu,\"pad_hooked\":%s}\n",
            input_focus::page_block_set.load()?"true":"false",(unsigned long long)input_focus::page_keyboard_held.load(),(unsigned long long)input_focus::page_mouse_held.load(),
            (unsigned long long)input_focus::page_menu_mouse_held.load(),(unsigned long long)input_focus::page_pad_skipped.load(),input_focus::pad_hooked?"true":"false");Log(held);}
        return false;};
    if(!shown){
        if(p.finished)return over();
        if(frames<30 || since(started)<kPageAfterS || !width || !height)return false;
        // The step review's L1: no title layer left from before the page (BuildTitleScreen runs only once the page is over, Step); the
        // tint's too (the final review's Low).
        shown=true;shown_at=now;precompile_page_shown=true;renderer.SetScreenLayer(nullptr);renderer.SetTintLayer(nullptr);
        char row[192]{};
        sprintf_s(row,"{\"event\":\"native_precompile_screen\",\"shown\":true,\"page\":true,\"done\":%llu,\"of\":%llu}\n",(unsigned long long)p.done,(unsigned long long)p.total);Log(row);}
    // R12h's L7: no input reaches the game while the page is drawn. The step review's L1: an overlay lost for the session (its open or
    // record failed: nothing drawn) shows no page, so it holds no input either (the page goes on to its end for the title's order);
    // the final review's L1: held again if a device reopen brings the overlay back.
    const bool lost=OverlayLost();
    if(lost)page_fx::StopSound();   // R12h's second tranche, its final review's M1: no sound without a drawn page, whatever the block
    if(input_focus::page_block_enabled){
        if(!lost && !input_focus::PageBlocks())input_focus::StartPageBlock();
        else if(lost && input_focus::PageBlocks()){input_focus::EndPageBlock();Log("{\"event\":\"native_precompile_input\",\"released\":\"overlay_lost\"}\n");}}
    if(p.done!=last_done){last_done=p.done;moved=now;}
    if(!p.finished && !closing && since(moved)>=kPageStallS){closing=true;closed_at=now;char row[192]{};
        sprintf_s(row,"{\"event\":\"native_precompile_screen\",\"stalled\":true,\"done\":%llu,\"of\":%llu,\"still_s\":%.0f}\n",(unsigned long long)p.done,(unsigned long long)p.total,double(since(moved)));Log(row);}
    if(p.finished && !closing && since(shown_at)>=kPageMinS){closing=true;closed_at=now;}
    float opacity=(std::min)(1.f,since(shown_at)/kPageFadeInS);
    if(closing){const float out=since(closed_at)/kPageFadeOutS;if(out>=1.f)return over();opacity*=1.f-out;}
    if(!width || !height)return true;   // the last frame kept until an output exists again (the crackle goes on: the page is still up)
    auto frame=std::make_shared<ov::Frame>();frame->width=width;frame->height=height;
    const float s=float(height)/720.f,cx=float(width)*0.5f,thick=(std::max)(2.f,3.f*s);
    const float fraction=p.finished?1.f:p.total?float(double(p.done)/double(p.total)):0.f;
    // The page: black over the whole output (the start logos and the title under it).
    frame->quads.push_back({0,0,float(width),float(height),0,0,0,0,{0,0,0,opacity},-1});
    // R12h's second tranche: the living background over the black (Thomas's picture, page_fx); its sound from its first frame.
    const bool pictured=page_fx::Draw(*frame,width,height,opacity);
    if(pictured && !lost)page_fx::StartSound(closing);   // the step review's M1: never without a drawn page; no music asked once fading out (I-0151)
    // The bar, 700 units wide (Thomas, 10:06: longer; 10:45: a little shorter), centred under the heading, the block at the bottom (its note 40 units above the edge).
    const float half=(std::min)(350.f*s,0.45f*float(width)),bar_y=596.f*s;   // the final review's L10: inside an output narrower than 7:6
    frame->quads.push_back({cx-half,bar_y,cx+half,bar_y+thick,0,0,0,0,{0.16f,0.15f,0.14f,opacity},-1});
    frame->quads.push_back({cx-half,bar_y,cx-half+2.f*half*(std::clamp)(fraction,0.f,1.f),bar_y+thick,0,0,0,0,{0.78f,0.62f,0.36f,opacity},-1});
    if(const PageText* text=AnyFont()?PageLanguage(since(shown_at)):nullptr){
        const PageWords* words=text->words;const ov::Chain title(text->title),body(text->body);
        const uint32_t blur=uint32_t((std::clamp)(std::lround(s),1L,long(ov::GlyphCache::kPad)));
        ov::TextStyle heading;heading.pixels=std::round(29.f*s);heading.colour={0.92f,0.88f,0.80f,opacity};heading.scale=s;heading.shadow.blur=blur;
        ov::TextStyle number=heading;number.pixels=std::round(19.f*s);number.colour={0.82f,0.80f,0.76f,opacity};
        ov::TextStyle note=number;note.pixels=std::round(15.f*s);note.colour=pictured?std::array<float,4>{0.66f,0.63f,0.58f,opacity}:std::array<float,4>{0.50f,0.48f,0.45f,opacity};   // lighter than R12h's 0.50 over the picture only (Thomas 11:09-11:10: the text and the percentage in contrast)
        const auto centred=[&](ov::Chain chain,const std::u32string& text,float baseline,const ov::TextStyle& style){
            ov::DrawText(*frame,chain,text,std::round(cx-ov::Measure(chain,text,style.pixels)*0.5f),baseline,style);};
        centred(title,ov::Utf8(words->title),576.f*s,heading);
        // The step review's L2: rounded down, « 100 » only once the work is done (the page stays up for the last pipelines).
        const int percent=p.finished?100:(std::min)(99,int(std::floor((std::clamp)(fraction,0.f,1.f)*100.f)));char digits[16]{};
        if(words->spaced_percent)sprintf_s(digits,"%d %%",percent);else sprintf_s(digits,"%d%%",percent);
        centred(body,ov::Utf8(digits),630.f*s,number);
        centred(body,ov::Utf8(words->note),680.f*s,note);}
    renderer.SetOverlay(std::move(frame));return true;}
// I-0132 R12e (D-0182, Thomas's mock-up .project/design/title-screen-mockup.png): the « Rekindled » title on DS3's title screen: under
// the game's logo (its movie 05_001_Title_Logo, laid out in DS3's 1280x720 units, centred, scaled by the output height: its letters at
// y 269 to 384), « REKINDLED » letter-spaced in ember colour in the titles' font (TsukuOldMinPro alone: never a stand-in body font, the
// step review's L4), between two rules fading outward. Once per visit to the title (the logo's movie advancing, kTitleGraceMs of grace;
// 15_cpu_service_and_input.inc NoteRekindledTitle) it fades in, then a glow crosses it from outside the word to outside the word, again every 10 s.
// The title stays under its pages and its message boxes (Thomas 2026-11-12 02:46: it replaces the old title): a page (Load Game, New
// Game's, the Options) fades the word out and dims the rest, a message box blurs the word (BuildTitleScreen says each layer's share);
// a loading screen, a film (New Game's opening) or character creation hides it all; the intro is not replayed (the step review's M2). A row when it shows and hides. The halo is the glyphs' blurred atlas (its pad, 3 output
// pixels at any size: narrower in 720-line units as the output grows, the step review's L5, kept). The embers and the smoke (a screen
// layer over the UI, below) are its second tranche.
// I-0132 R12e: the title's embers and smoke, in the screen layer (after DS3's UI, a screen blend: they light its black and leave its
// white logo as it is; an underlay before it showed nothing in r12e-film3, the title movie read as opaque). Their second look (Thomas,
// 2026-11-11 23:24 and 00:08: more embers, brighter and bigger, crossing the white title if they must; the smoke orange at its edges, as
// D-0182's mock-up, the first grey smoke « laide »): the mock-up's warm smoke banks along the bottom and the sides, lit orange from below,
// and its ember field, glowing flakes and a few large blurred ones near the bottom; the ember field as dense as Thomas's animated mock-up
// (2026-11-12 00:07, its sparks over the whole height; its grey smoke not kept: « laide », the orange-edged one preferred). Six images made
// once, at the title's first frame: a soft dot (the embers' halo, the large ones, the glows), a wispy cloud (a radial falloff carved by
// value noise into wisps) and its rim (the cloud's edge band: the orange of its edges), the burnt ring, the ash flakes and the hot core;
// the tint layer adds the logo's burn.
// Laid out in DS3's 1280x720 units around the centre, scaled by the output height, as wide as the output; simulated on the engine
// thread from the frame's time step (at most 0.1 s), deterministic (an LCG). `strength` is the title's fade.
namespace title_fx {
uint32_t seed=0x2D3E5A17u;
float Random() noexcept {seed=seed*1664525u+1013904223u;return float(seed>>8)/16777216.f;}
ov::Image Dot(){
    static const ov::Image dot=[]{constexpr uint32_t n=32;auto bytes=std::make_shared<std::vector<uint8_t>>(n*n);
        for(uint32_t y=0;y<n;++y)for(uint32_t x=0;x<n;++x){const float dx=(float(x)+0.5f)/n*2.f-1.f,dy=(float(y)+0.5f)/n*2.f-1.f;
            const float r=std::sqrt(dx*dx+dy*dy);(*bytes)[y*n+x]=uint8_t(std::lround(255.f*std::clamp(std::exp(-r*r*4.f)-0.018f,0.f,1.f)));}
        return ov::Image{0x52454B20ull,1,n,n,ov::Format::Coverage8,std::move(bytes)};}();
    return dot;}
float Lattice(int x,int y,uint32_t salt) noexcept {uint32_t h=uint32_t(x)*0x8DA6B343u^uint32_t(y)*0xD8163841u^salt*0xCB1AB31Fu;h^=h>>13;h*=0x5BD1E995u;h^=h>>15;return float(h&0xFFFFu)/65535.f;}
float Noise(float x,float y,uint32_t salt) noexcept {const int ix=int(std::floor(x)),iy=int(std::floor(y));const float fx=x-float(ix),fy=y-float(iy);
    const float sx=fx*fx*(3.f-2.f*fx),sy=fy*fy*(3.f-2.f*fy);
    const float a=Lattice(ix,iy,salt),b=Lattice(ix+1,iy,salt),c=Lattice(ix,iy+1,salt),d=Lattice(ix+1,iy+1,salt);
    return a+(b-a)*sx+(c-a)*sy+(a-b-c+d)*sx*sy;}
// The cloud's density at (u, v) in 0..1: a soft disc carved by three octaves of noise, warped once (wisps rather than blobs).
// Thomas (2026-11-21 23:07): the smoke with fewer streaks: the 16-cycle octave (8 texels a cycle, about 40 output pixels once a bank is
// scaled up) and the rim's gradient of it drew its streaks; now 2, 4 and 8 cycles (I-0140 tranche 34).
// FIXED(I-0140 t34 title smoke, 2026-11-22): Title screen, under a page; witness i140-t34-thomas-nat, i140-t34e-thomas-nat: the rules' five
//   steps and hard rows gone, the smoke's wisp streaks gone with no straight band at the banks' edges (levels x5, one still); the Load Game
//   list's panels within 0.6 % of tranche 32's; Thomas accepted the stills 2026-11-22. D-0317.
float Density(float u,float v) noexcept {
    const float wu=u+0.18f*(Noise(u*3.f,v*3.f,7)-0.5f),wv=v+0.18f*(Noise(u*3.f+5.f,v*3.f,8)-0.5f);
    const float dx=wu*2.f-1.f,dy=wv*2.f-1.f,r=std::sqrt(dx*dx+dy*dy),falloff=std::clamp(1.f-r,0.f,1.f);
    const float n=0.22f*Noise(wu*2.f,wv*2.f,4)+0.43f*Noise(wu*4.f,wv*4.f,1)+0.35f*Noise(wu*8.f,wv*8.f,2);
    return std::clamp((falloff*1.6f)*(n*1.9f-0.55f),0.f,1.f);}
// The cloud (its density) and its rim, 128 texels a side. The rim is the band at the cloud's outer edge (where the density, blurred over
// 9 texels, is about 0.14), uneven along it (a 5-cycle noise): the orange of its edges. It was the density's gradient, which also lit
// every wisp's border inside the cloud (Thomas's streaks, I-0140 tranche 34); the two images' mean coverage about as before (0.19 and
// 0.17 against 0.23 and 0.17, computed offline on this code's copy).
// FIXED(I-0140 t34 title smoke, 2026-11-22): the smoke cloud and its rim image (its witness at this key's full mark in
//   16b_rekindled_overlay.inc). D-0317.
ov::Image CloudImage(bool rim){
    constexpr uint32_t n=128;
    static const std::shared_ptr<const std::vector<float>> field=[]{auto d=std::make_shared<std::vector<float>>(n*n);
        for(uint32_t y=0;y<n;++y)for(uint32_t x=0;x<n;++x)(*d)[y*n+x]=Density((float(x)+0.5f)/n,(float(y)+0.5f)/n);return d;}();
    const auto make=[&](bool edge){auto bytes=std::make_shared<std::vector<uint8_t>>(n*n);
        std::vector<float> blurred;
        if(edge){   // a separable 9-texel box blur, clamped at the borders
            const auto pass=[&](const std::vector<float>& from,bool across){std::vector<float> to(n*n);
                for(uint32_t y=0;y<n;++y)for(uint32_t x=0;x<n;++x){float sum=0.f;
                    for(int k=-4;k<=4;++k){const int xx=std::clamp(int(x)+(across?k:0),0,int(n)-1),yy=std::clamp(int(y)+(across?0:k),0,int(n)-1);sum+=from[size_t(yy)*n+size_t(xx)];}
                    to[y*n+x]=sum/9.f;}
                return to;};
            blurred=pass(pass(*field,true),false);}
        for(uint32_t y=0;y<n;++y)for(uint32_t x=0;x<n;++x){const float d=(*field)[y*n+x];float value=d;
            if(edge){const float band=(blurred[y*n+x]-0.14f)/0.24f,u=(float(x)+0.5f)/n,v=(float(y)+0.5f)/n;
                value=std::exp(-band*band)*(0.35f+0.65f*Noise(u*5.f,v*5.f,9))*std::clamp(d*5.f,0.f,1.f);}
            // Both images faded over the 16 texels at their border (a smoothstep; the final review's M1: the density still 0.11 at the
            // border and the band up to 0.49 there, cut by the quad's straight edges): the border texels under 0.002 (offline).
            const float border=std::clamp(((std::min)((std::min)(float(x),float(n-1-x)),(std::min)(float(y),float(n-1-y)))+0.5f)/16.f,0.f,1.f);
            value*=border*border*(3.f-2.f*border);
            (*bytes)[y*n+x]=uint8_t(std::lround(255.f*std::clamp(value,0.f,1.f)));}
        return ov::Image{edge?0x52454B22ull:0x52454B21ull,3,n,n,ov::Format::Coverage8,std::move(bytes)};};
    static const ov::Image cloud=make(false),edge=make(true);
    return rim?edge:cloud;}
// Thomas's mock-up's drawing behind the title (2026-11-12 02:14: « un petit dessin dans le fond »): a burnt ring, a sword through
// it. The ring's image made once, 384 texels a side over the ring's box, burnt as the mock-up's (the coordinator, Thomas asleep,
// 05:58: r12e-film8's ring too clean and even): a stroke of uneven width, charred gaps, ember spots along it, short cracks running
// out of it, a few sparks beside it, a faint glow; its lower part fading out behind the logo. Noise sampled on the circle (no seam).
ov::Image SignImage(){
    static const ov::Image sign=[]{constexpr uint32_t n=384;auto bytes=std::make_shared<std::vector<uint8_t>>(n*n);
        constexpr float kRadius=0.86f,kTau=6.2831853f;constexpr int kCracks=72;
        for(uint32_t y=0;y<n;++y)for(uint32_t x=0;x<n;++x){const float dx=(float(x)+0.5f)/n*2.f-1.f,dy=(float(y)+0.5f)/n*2.f-1.f;
            const float r=std::sqrt(dx*dx+dy*dy),angle=std::atan2(dy,dx),d=r-kRadius;
            const float ca=std::cos(angle),sa=std::sin(angle);
            const float fade=std::clamp((0.25f-dy)*2.f,0.f,1.f);
            if(fade<=0.f || std::fabs(d)>0.14f){(*bytes)[y*n+x]=0;continue;}
            // Charred gaps (the stroke gone over a third of the ring), its width uneven, ember spots along it.
            const float keep=std::clamp((Noise(ca*4.f+20.f,sa*4.f,21)-0.36f)*5.f,0.f,1.f);
            const float width=0.004f+0.011f*Noise(ca*7.f+40.f,sa*7.f,24);
            const float spots=std::pow(Noise(ca*26.f+60.f,sa*26.f+r*20.f,22),2.f)*1.7f+0.15f;
            const float stroke=std::exp(-std::pow(d/width,2.f))*spots*keep;
            // Cracks: at some of seventy-two angles, a thin line running out of the stroke (outward or inward), fading with distance.
            const float slot=angle/kTau*float(kCracks),nearest=std::round(slot),tangent=std::fabs(slot-nearest)*kTau*r/float(kCracks);
            // The final review's L6: the slots wrapped (one slot at the ring's left point).
            const int index=((int(nearest)%kCracks)+kCracks)%kCracks;const float pick=Lattice(index,3,25),reach=0.02f+0.07f*Lattice(index,5,26),side=Lattice(index,7,27)<0.5f?1.f:-1.f;
            const float run=d*side;
            const float crack=pick>0.55f && run>0.f && run<reach?std::exp(-std::pow(tangent/0.0035f,2.f))*(1.f-run/reach)*0.9f*keep:0.f;
            // A few sparks beside the stroke, and the glow.
            const float spark=Lattice(int(x),int(y),28)>0.9985f && std::fabs(d)<0.06f?0.8f:0.f;
            const float glow=std::exp(-std::pow(d/0.045f,2.f))*0.22f*(0.4f+0.6f*keep);
            (*bytes)[y*n+x]=uint8_t(std::lround(255.f*std::clamp((stroke+crack+spark+glow)*fade,0.f,1.f)));}
        return ov::Image{0x52454B23ull,2,n,n,ov::Format::Coverage8,std::move(bytes)};}();
    return sign;}
// An ember (Thomas, 2026-11-12 02:13: the motion « pas très naturel », a steady rise with a regular sine sway): its velocity follows
// a turbulent field (a gust shared by all, eddies drifting through the field) with inertia, its buoyancy falls as it cools, and its
// heat (its brightness, its size, its colour from yellow to red) runs out over its life.
// An ember's look (Thomas, 2026-11-12 02:36: the motion good, the particles to look more like embers): a flake of glowing ash, not a
// soft dot: four irregular flakes (sharp edged, uneven: a stretched ellipse carved by noise) in one 128x32 image, and a sharp hot dot
// for its core (white-yellow), over its orange flake and a faint red halo.
ov::Image FlakeImage(){
    static const ov::Image flakes=[]{constexpr uint32_t w=128,h=32;auto bytes=std::make_shared<std::vector<uint8_t>>(w*h);
        constexpr float ax[4]{1.f,0.62f,0.9f,1.f},ay[4]{0.55f,1.f,0.8f,0.4f};
        for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w;++x){const uint32_t cell=x/32;const float u=(float(x%32)+0.5f)/32.f*2.f-1.f,v=(float(y)+0.5f)/32.f*2.f-1.f;
            const float e=(u/ax[cell])*(u/ax[cell])+(v/ay[cell])*(v/ay[cell]),n=Noise(u*3.f+float(cell)*9.f,v*3.f,31);
            const float shape=std::exp(-e*2.2f)*(0.55f+0.8f*n);(*bytes)[y*w+x]=uint8_t(std::lround(255.f*std::clamp((shape-0.22f)*2.6f,0.f,1.f)));}
        return ov::Image{0x52454B24ull,1,w,h,ov::Format::Coverage8,std::move(bytes)};}();
    return flakes;}
ov::Image HotImage(){
    static const ov::Image hot=[]{constexpr uint32_t n=16;auto bytes=std::make_shared<std::vector<uint8_t>>(n*n);
        for(uint32_t y=0;y<n;++y)for(uint32_t x=0;x<n;++x){const float dx=(float(x)+0.5f)/n*2.f-1.f,dy=(float(y)+0.5f)/n*2.f-1.f;
            (*bytes)[y*n+x]=uint8_t(std::lround(255.f*std::clamp(std::exp(-(dx*dx+dy*dy)*9.f)*1.15f-0.05f,0.f,1.f)));}
        return ov::Image{0x52454B25ull,1,n,n,ov::Format::Coverage8,std::move(bytes)};}();
    return hot;}
// The rules beside the word (Thomas, 2026-11-21 23:07: smooth, not pixelated; I-0140 tranche 34): one quad a side sampling this image,
// its u from the word outward, its v across. Along: a fade-in over its first 2 %, 0 at its first texel (no hard inner end), then a
// smooth fall to 0 at the outer end, (1 - u)^0.85, its mean 0.53 (it was five plain quads at 1, 0.8, 0.6, 0.4 and 0.2: steps, their mean 0.6). Across: a
// Gaussian 1.5 units wide at half height, its integral 1.56 units (the old bar 1.6 units tall), in a quad 8 units tall (no hard edge).
// FIXED(I-0140 t34 title smoke, 2026-11-22): the smooth rule image (its witness at this key's full mark in 16b_rekindled_overlay.inc).
//   D-0317.
ov::Image RuleImage(){
    static const ov::Image rule=[]{constexpr uint32_t w=256,h=32;auto bytes=std::make_shared<std::vector<uint8_t>>(w*h);
        for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w;++x){const float u=(float(x)+0.5f)/w,v=((float(y)+0.5f)/h-0.5f)/0.11f;
            const float along=std::clamp(float(x)/(0.02f*w),0.f,1.f)*std::pow(1.f-u,0.85f);   // the review of 49aa2aa00, L2: texel 0 at 0
            (*bytes)[y*w+x]=uint8_t(std::lround(255.f*std::clamp(along*std::exp(-v*v),0.f,1.f)));}
        return ov::Image{0x52454B27ull,1,w,h,ov::Format::Coverage8,std::move(bytes)};}();
    return rule;}
// The logo's burn (Thomas, 2026-11-12 08:01: « un effet cramoisi, brûlé, à Dark Souls III et Rekindled »): charred patches and specks,
// 256x64 texels over the logo's letters, faded at the image's border (no straight edge), multiplied crimson in the tint layer.
ov::Image BurnImage(){
    static const ov::Image burn=[]{constexpr uint32_t w=256,h=64;auto bytes=std::make_shared<std::vector<uint8_t>>(w*h);
        for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w;++x){const float u=(float(x)+0.5f)/w,v=(float(y)+0.5f)/h;
            const float border=std::clamp((0.5f-std::fabs(u-0.5f))*12.f,0.f,1.f)*std::clamp((0.5f-std::fabs(v-0.5f))*6.f,0.f,1.f);
            // Fine stains (2 to 6 units) and thin cracks (the Fable comparison, 08:30: the patches read as pink blush).
            const float patches=std::clamp((0.45f*Noise(u*18.f,v*4.5f,41)+0.35f*Noise(u*48.f,v*12.f,42)+0.20f*Noise(u*110.f,v*28.f,47)-0.40f)*3.f,0.f,1.f);
            const float crack=std::clamp(1.f-std::fabs(Noise(u*30.f,v*7.5f,48)-0.5f)*28.f,0.f,1.f)*0.8f;
            const float specks=Lattice(int(x),int(y),43)>0.985f?0.7f:0.f;
            (*bytes)[y*w+x]=uint8_t(std::lround(255.f*std::clamp((patches+crack+specks)*border,0.f,1.f)));}
        return ov::Image{0x52454B26ull,1,w,h,ov::Format::Coverage8,std::move(bytes)};}();
    return burn;}
struct Ember {float x{},y{},vx{},vy{},lift{},heat{},life{},age{},size{},flicker{},warm{};bool big{},front{};uint8_t flake{};};   // front: drawn over the title (Thomas, 02:44)
struct Smoke {float x{},y{},size{},drift{},rise{},alpha{},turn{},phase{};};
// 320 embers (Thomas, 08:58: 120 to 170 seen at a time; r12e-film13 showed about 60 of 200).
std::array<Ember,320> embers;std::array<Smoke,10> clouds;bool seeded{};
// The field's half width in 720-line units, the output's (at least 16:9's 640: the second step review's M2, wider outputs filled).
float field_half=640.f;
// An ember from below the screen (`anywhere`: at a random height, the first frame's); 9 % large and blurred, lower and slower.
void Spawn(Ember& e,bool anywhere) noexcept {
    e.big=Random()<0.09f;const float kind=Random();   // big ones 9 %; then 70 % small, 20 % medium (the Fable comparison)
    // Upwind (the wind blows to the right, Thomas 02:18): from below the screen (its right 200 units left out), or one in three from its left edge.
    if(!anywhere && Random()<0.33f){e.x=-field_half-30.f;e.y=200.f+560.f*Random();}
    else{e.x=anywhere?(field_half-40.f)*(2.f*Random()-1.f):-field_half+(2.f*field_half-200.f)*Random();e.y=anywhere?80.f+680.f*Random():740.f+80.f*Random();}
    e.lift=e.big?50.f+50.f*Random():60.f+70.f*Random();e.vx=(Random()-0.5f)*20.f;e.vy=-e.lift*(0.6f+0.4f*Random());
    // Their life 8 to 16 s (r12e-film7: they died low at 4 to 10 s, the top empty); the Fable review's H1: this line's statements once
    // sat after a comment.
    e.life=e.big?9.f+6.f*Random():8.f+8.f*Random();e.age=anywhere?e.life*0.8f*Random():0.f;e.heat=1.f-e.age/e.life;
    e.size=e.big?9.f+8.f*Random():kind<0.78f?1.4f+1.2f*Random():2.6f+2.2f*Random();
    e.warm=Random();e.flicker=97.f*Random();e.flake=uint8_t(Random()*3.999f);e.front=!e.big && Random()<0.12f;
    if(e.big){e.x=(Random()<0.5f?-1.f:1.f)*(field_half-160.f*Random());if(!anywhere)e.y=740.f+80.f*Random();}}   // the big ones at the edges
// The smoke banks: along the bottom (the deepest), up the left and right sides, a few higher at the edges; none at the centre's top.
// Each bank placed wholly below the output (the final review's M1: never a pop at the bottom edge); Seed spreads the first ones along their way.
void PlaceCloud(Smoke& c,size_t i) noexcept {
    const size_t bank=i%4;   // 0, 1 the bottom; 2 the left side; 3 the right side
    c.size=320.f+280.f*Random();c.y=720.f+c.size*0.5f+120.f*Random();
    if(bank<2){const float side=bank==0?-1.f:1.f;c.x=side*(field_half*0.45f+field_half*0.5f*Random());}
    else{const float side=bank==2?-1.f:1.f;c.x=side*(field_half-60.f-160.f*Random());}
    c.drift=(Random()-0.5f)*8.f;c.rise=6.f+9.f*Random();c.alpha=0.045f+0.035f*Random();c.turn=Random()<0.5f?0.f:1.f;c.phase=6.2832f*Random();}   // the alpha: Thomas, 08:55, too much smoke at 0.11 to 0.17
void Seed() noexcept {
    for(auto& e:embers)Spawn(e,true);
    // The banks spread along their path at the start (Thomas, 2026-11-12 11:30: two dense blocks on each side at first, the drifting
    // and thinning later liked): each placed below the output, then moved up a random part of its way to its fade-out (y 380).
    for(size_t i=0;i<clouds.size();++i){auto& c=clouds[i];PlaceCloud(c,i);c.y-=Random()*(c.y-380.f);}
    seeded=true;}
// `over`: the title's overlay frame (alpha blended, after the word): about one small or medium ember in eight (12 %, never a large one)
// is drawn there, in front of the title (Thomas,
// 2026-11-12 02:44: « les particules peuvent se placer devant le titre »; a screen blend leaves nothing on the white letters).
// `box`: a message box's eased presence (0 to 1): the glow around the titles and the embers over the box's area go out behind it
// (Thomas, 2026-11-12 09:43: the box « plus très bien lisible à cause du orange en fond »).
std::shared_ptr<ov::Frame> Build(uint32_t width,uint32_t height,float dt,float strength,float t,ov::Frame* over,float box){
    const float s=float(height)/720.f,cx=float(width)*0.5f;field_half=(std::max)(640.f,cx/s);
    if(!seeded)Seed();
    dt=std::clamp(dt,0.f,0.1f);
    auto frame=std::make_shared<ov::Frame>();frame->width=width;frame->height=height;
    frame->images.push_back(CloudImage(false));frame->images.push_back(Dot());frame->images.push_back(CloudImage(true));
    frame->images.push_back(SignImage());frame->images.push_back(FlakeImage());frame->images.push_back(HotImage());   // 3, 4, 5
    // The sign (the mock-up's, in 720-line units: the ring's centre 287 units down, its radius 161; the sword from 18 units down to the
    // ring's centre), behind the title (the screen blend leaves the white logo as it is), breathing slowly.
    {const float breath=0.8f+0.2f*Noise(t*0.5f,3.5f,23),a=0.85f*strength*breath*(1.f-0.6f*box),ring=161.f/0.86f,cy=287.f;   // fainter behind a box (the step review's M2)
        frame->quads.push_back({cx-ring*s,(cy-ring)*s,cx+ring*s,(cy+ring)*s,0,0,384,384,{1.f,0.42f,0.10f,a},3});
        frame->quads.push_back({cx-9.f*s,18.f*s,cx+9.f*s,cy*s,0,0,32,32,{1.f,0.38f,0.08f,a*0.35f},1});   // the sword's glow
        frame->quads.push_back({cx-1.6f*s,18.f*s,cx+1.6f*s,cy*s,0,0,32,32,{1.f,0.55f,0.18f,a},1});       // its blade, a burning line
        frame->quads.push_back({cx-22.f*s,(cy-ring*0.86f-4.f)*s,cx+22.f*s,(cy-ring*0.86f+4.f)*s,0,0,32,32,{1.f,0.5f,0.15f,a*0.8f},1});}   // its guard on the ring
    // No glow behind the titles (Thomas, 2026-11-12 11:32: « Enlève la tâche orangée derrière le titre aussi, la coloration des lettres
    // suffit »; it had been the 08:01 crimson glow, then the Fable comparison's brown-orange one): only a faint warmth behind the ring.
    frame->quads.push_back({cx-170.f*s,(230.f-110.f)*s,cx+170.f*s,(230.f+110.f)*s,0,0,32,32,{0.45f,0.22f,0.08f,0.22f*strength*(1.f-0.9f*box)},1});
    // A warm glow along the bottom (the fire below the mock-up's smoke): two wide soft dots at the corners and one at the centre.
    for(int k=0;k<3;++k){const float gx=k==1?0.f:(k==0?-1.f:1.f)*(field_half-120.f),gw=k==1?520.f:420.f,gy=760.f,gh=k==1?240.f:320.f,ga=k==1?0.04f:0.09f;
        frame->quads.push_back({cx+(gx-gw)*s,(gy-gh)*s,cx+(gx+gw)*s,(gy+gh)*s,0,0,32,32,{1.f,0.36f,0.08f,ga*strength},1});}
    const float gust_smoke=0.3f*70.f*(0.25f+1.1f*Noise(t*0.22f,0.5f,11));   // the smoke with a third of the wind
    // The smoke: a dark warm body, then its rim in orange (the edges lit from below), fading out as it rises past the logo's height.
    for(size_t i=0;i<clouds.size();++i){auto& c=clouds[i];c.phase+=dt*0.15f;c.x+=(c.drift+gust_smoke+std::sin(c.phase)*4.f)*dt;c.y-=c.rise*dt;
        // The Fable review's M3: recycled once faded out at the top (rise 0), or blown wholly off the right (back off the left).
        if(c.y<380.f)PlaceCloud(c,i);   // faded out at y 380 (never in front of the titles)
        else if(c.x-c.size*0.5f>field_half)c.x=-field_half-c.size*0.5f;
        const float rise=std::clamp((c.y-380.f)/260.f,0.f,1.f),a=c.alpha*strength*rise*std::clamp(t/4.f,0.f,1.f);if(a<=0.002f)continue;   // the smoke in over 4 s
        const float x0=cx+(c.x-c.size*0.5f)*s,y0=(c.y-c.size*0.5f)*s,x1=cx+(c.x+c.size*0.5f)*s,y1=(c.y+c.size*0.5f)*s;
        const float u0=c.turn*128.f,u1=128.f-u0;   // every other cloud mirrored (fewer repeats of one image)
        const float lit=std::clamp((c.y-260.f)/420.f,0.f,1.f);   // the lower, the more lit from below
        frame->quads.push_back({x0,y0,x1,y1,u0,0,u1,128,{0.50f,0.30f+0.04f*lit,0.17f,a},0});   // brown
        frame->quads.push_back({x0,y0,x1,y1,u0,0,u1,128,{1.f,0.50f+0.08f*lit,0.20f,a*(0.35f+0.45f*lit)},2});}
    // The embers: a red halo, a short trail, an ash flake and a hot core each; the large ones a soft blur.
    // The air: a wind to the right shared by every ember (its gusts slow), and eddies (two noise fields drifting up through the field); each
    // ember's velocity eases toward the air's plus its own buoyancy (inertia: no ember turns at once), the buoyancy its heat's.
    // The wind (Thomas, 2026-11-12 02:18: « comme un vent qui souffle sur les braises »): steady to the right, its gusts doubling it or
    // dropping it to a breath, every few seconds.
    const float gust=70.f*(0.25f+1.1f*Noise(t*0.22f,0.5f,11))+22.f*(Noise(t*0.9f,2.5f,15)-0.5f);
    const int32_t over_dot=over?ov::ImageIndex(*over,Dot()):-1,over_flake=over?ov::ImageIndex(*over,FlakeImage()):-1,over_hot=over?ov::ImageIndex(*over,HotImage()):-1;
    for(auto& e:embers){
        e.age+=dt;e.heat=1.f-e.age/e.life;
        if(e.heat<=0.f || e.y<20.f || std::fabs(e.x)>field_half+60.f){Spawn(e,false);continue;}
        const float ex=e.x*0.0055f,ey=e.y*0.0055f;
        const float swirl_x=90.f*(Noise(ex+t*0.07f,ey+t*0.28f,12)-0.5f),swirl_y=50.f*(Noise(ex+7.3f,ey+t*0.28f,13)-0.5f);
        const float want_x=gust+swirl_x,want_y=-e.lift*(0.7f+0.3f*e.heat)+swirl_y;
        const float ease_x=(std::min)(1.f,dt*(e.big?0.8f:1.8f)),ease_y=(std::min)(1.f,dt*(e.big?0.6f:1.2f));
        e.vx+=(want_x-e.vx)*ease_x;e.vy+=(want_y-e.vy)*ease_y;e.x+=e.vx*dt;e.y+=e.vy*dt;
        // Seen: born over 0.4 s, gone as it cools, dimmer below the screen's bottom edge and above the logo's top; a flicker as an
        // ember's own noise (not a sine).
        const float born=std::clamp(e.age/0.4f,0.f,1.f),edges=std::clamp((780.f-e.y)/100.f,0.f,1.f)*std::clamp((e.y-20.f)/(e.big?300.f:160.f),0.f,1.f);
        const float flicker=0.6f+0.4f*Noise(t*7.f+e.flicker,e.flicker,14),glow=std::pow((std::max)(e.heat,0.f),0.45f);
        // Few at full brightness (warm^3), fewer over the logo's block (x within 510, y 240 to 460: the Fable comparison).
        const float middle=std::clamp((510.f-std::fabs(e.x))/60.f,0.f,1.f)*std::clamp((e.y-240.f)/40.f,0.f,1.f)*std::clamp((460.f-e.y)/40.f,0.f,1.f);
        const float boxed_area=box*std::clamp((360.f-std::fabs(e.x))/40.f,0.f,1.f)*std::clamp((e.y-240.f)/30.f,0.f,1.f)*std::clamp((460.f-e.y)/30.f,0.f,1.f);
        const float a=strength*born*edges*flicker*glow*(0.8f+0.2f*e.warm*e.warm)*(1.f-0.35f*middle)*(1.f-0.95f*boxed_area);if(a<=0.004f)continue;
        const std::array<float,3> colour{1.f,0.24f+0.40f*glow*(0.5f+0.5f*e.warm),0.04f+0.16f*glow*e.warm};   // cooler: redder
        const float px=cx+e.x*s,py=e.y*s,shrink=0.55f+0.45f*glow;
        ov::Frame& to=e.front && over && over_dot>=0 && over_flake>=0 && over_hot>=0?*over:*frame;   // a full image list: behind
        const int32_t dot_at=&to==frame.get()?1:over_dot,flake_at=&to==frame.get()?4:over_flake,hot_at=&to==frame.get()?5:over_hot;
        if(e.big){const float r=e.size*s*shrink;frame->quads.push_back({px-r,py-r,px+r,py+r,0,0,32,32,{colour[0],colour[1]*0.85f,colour[2],a*0.55f},1});continue;}
        // A red halo, its trail (three fainter flakes behind it along its motion), the orange flake, then the hot core (white-yellow, the
        // hotter the bigger, flaring with the flicker).
        const float core=e.size*s*shrink,halo=core*2.6f,u0=32.f*float(e.flake);
        to.quads.push_back({px-halo,py-halo,px+halo,py+halo,0,0,32,32,{1.f,0.22f+0.12f*glow,0.04f,a*0.30f},dot_at});
        for(int k=1;k<=3;++k){const float back=0.02f*float(k),bx=px-e.vx*back*s,by=py-e.vy*back*s,r=core*(1.f-0.22f*float(k));   // its trail, along the wind
            to.quads.push_back({bx-r,by-r,bx+r,by+r,u0,0,u0+32.f,32,{1.f,colour[1]*0.7f,colour[2]*0.5f,a*(0.55f-0.15f*float(k))},flake_at});}
        to.quads.push_back({px-core,py-core,px+core,py+core,u0,0,u0+32.f,32,{colour[0],colour[1],colour[2],a},flake_at});
        const float hot=core*(0.35f+0.25f*glow)*(0.85f+0.3f*flicker);
        to.quads.push_back({px-hot,py-hot,px+hot,py+hot,0,0,16,16,{1.f,0.88f+0.1f*glow,0.55f+0.35f*glow,a*glow},hot_at});}
    return frame;}
}
uint64_t TickAge(uint64_t tick,uint64_t now) noexcept {return now>tick?now-tick:0;}
// The logo's grace (the final review's L1: a stall at the title does not end the visit) and a cover's hold (its M1: the Load Game list's
// confirm to the loading screen was 0.69 s in r12e-film4, the word came back between them; the last step review's M1: 1.5 s, room for
// a slower load; a return from the list shows the word again 1.5 s later), one for the step and the title (the last step review's L2).
constexpr uint64_t kTitleGraceMs=500,kCoverHoldMs=1500;   // a tick stored after `now` is fresh (the step review's L1)
bool BuildTitleScreen(uint32_t width,uint32_t height) {
    // `intro`: the intro's clock starts at the visit's first uncovered frame (a title that opens under a cover keeps its fade-in and its
    // glow for when the cover closes; the offline notices came 14.7 s after the title's first frames in r12e-film2).
    static LARGE_INTEGER since{},last{};static float presence{},quiet{},boxq{},dimq{},coverq{};static bool at_title{},shown{},intro{};   // quiet: 1 under a page or a box
    const uint64_t logo=rekindled_title_logo_tick.load(std::memory_order_relaxed),cover=rekindled_title_cover_tick.load(std::memory_order_relaxed),now=GetTickCount64();
    // The final review's L1: 500 ms of grace for the logo (a stall at the title does not end the visit); M1: a cover holds the word off
    // until kCoverHoldMs after its last advance (the Load Game list's confirm to the loading screen: 0.69 s in r12e-film4, the word came back).
    const uint64_t dim=rekindled_title_dim_tick.load(std::memory_order_relaxed);
    const bool title=logo && TickAge(logo,now)<kTitleGraceMs,covered=cover && TickAge(cover,now)<kCoverHoldMs,dimmed=dim && TickAge(dim,now)<kCoverHoldMs;   // the Fable review's M1: no rise in the confirm-to-loading gap
    const uint64_t notice=rekindled_title_notice_tick.load(std::memory_order_relaxed);const bool boxed=notice && TickAge(notice,now)<400;
    if(!title && !shown && !at_title)return false;   // the final review's L4: in play, no QPC read (one tick count, two loads)
    LARGE_INTEGER clock{},frequency{};QueryPerformanceCounter(&clock);QueryPerformanceFrequency(&frequency);   // the step review's L3: a smooth clock
    if(!title)at_title=false;
    else if(!at_title){at_title=true;intro=false;last=clock;presence=0.f;quiet=boxq=dimq=coverq=0.f;}   // the last step review's L3: no state carried over
    if(at_title && !covered && !intro && fonts[0].cache){intro=true;since=clock;presence=1.f;}   // the final review's L2: once the font is read
    const float dt=float(double(clock.QuadPart-last.QuadPart)/double(frequency.QuadPart));last=clock;
    // Under a title page the title is dimmed to 0.3 (Thomas, 02:46): the screen layer (the ring, embers and smoke) stays at 0.3 over the
    // page, while the word and the tint fade out with the page's own ease (`dimq`, I-0140 tranche 32); the 0.3 also shapes the word's
    // return after a page (from 0.09, `fade`). A loading screen hides it.
    if(at_title){const float target=covered?0.f:dimmed?0.3f:1.f;presence=presence>target?(std::max)(target,presence-dt/0.15f):(std::min)(target,presence+dt/0.3f);}
    // A loading screen's cover: the title's layers kept until the tint's own ease is over (the final review's Low: it cleared at about 35 %
    // when a loading screen followed a page, `presence` reaching 0 first).
    if(!at_title || !intro || (presence<=0.f && coverq>=1.f) || !fonts[0].cache || !width || !height){   // no word before its intro
        if(shown){shown=false;renderer.SetOverlay(nullptr);renderer.SetScreenLayer(nullptr);renderer.SetTintLayer(nullptr);char row[96]{};sprintf_s(row,"{\"event\":\"native_rekindled_title\",\"shown\":false,\"covered\":%s}\n",at_title?"true":"false");Log(row);}
        return false;}
    if(!shown){shown=true;Log("{\"event\":\"native_rekindled_title\",\"shown\":true}\n");}
    const float t=float(double(clock.QuadPart-since.QuadPart)/double(frequency.QuadPart));
    auto frame=std::make_shared<ov::Frame>();frame->width=width;frame->height=height;
    const float s=float(height)/720.f,cx=float(width)*0.5f,baseline=446.f*s;
    ov::GlyphCache* const chain_one[]{fonts[0].cache.get()};const ov::Chain title_chain(chain_one);
    ov::TextStyle letter;letter.pixels=std::round(52.f*s);letter.scale=s;letter.shadow.on=true;letter.shadow.distance=0;
    letter.shadow.blur=uint32_t(ov::GlyphCache::kPad);letter.shadow.alpha=1.f;
    const char32_t word[]=U"REKINDLED";constexpr size_t letters=9;
    const float spacing=22.f*s;float widths[letters]{},total=0;
    for(size_t i=0;i<letters;++i){widths[i]=ov::Measure(title_chain,std::u32string_view(&word[i],1),letter.pixels);total+=widths[i];}
    total+=spacing*float(letters-1);
    // The fade-in (1.2 s, after 0.6 s: the logo's own fade) and the glow's pass (from 2.4 s, 2.2 s across, from 150 units before the
    // word to 150 units after it: no letter lit at its start or end, the step review's L2; its band about one letter).
    // Our layers are drawn over DS3's UI (the Fable review's M2: the box's text stays readable). Under a page the word fades out (DS3's
    // own logo stays, dimmed by the page; the final review's M2), the embers, smoke and ring stay at 0.3 (`presence`; I-0140 tranche 34),
    // the tint and its burn fade out with it (tranche 32, below). Under a message box (Thomas, 2026-11-12 09:43, 11:30 and 12:25) the word blurred rather than darkened (its sharp glyphs
    // fade out, its blurred copy, the shadow atlas, fades in, back to sharp when the box closes), the rules at 35 %, the ring at 0.4, the
    // embers and the warmth out over the box's area, the front embers behind, the burn off. All eased over 0.2 s (`quiet`, `boxq`,
    // `dimq`), the loading screens' `coverq` over 0.15 s.
    quiet=std::clamp(quiet+((dimmed || boxed)?1.f:-1.f)*dt/0.2f,0.f,1.f);boxq=std::clamp(boxq+(boxed?1.f:-1.f)*dt/0.2f,0.f,1.f);dimq=std::clamp(dimq+(dimmed?1.f:-1.f)*dt/0.2f,0.f,1.f);coverq=std::clamp(coverq+(covered?1.f:-1.f)*dt/0.15f,0.f,1.f);   // boxq: the last step review's M1
    const float fade=std::clamp((t-0.6f)/1.2f,0.f,1.f)*(dimmed?1.f:presence*presence)*(1.f-dimq);
    // The glow again every 10 s after its first pass (Thomas, 2026-11-12 02:45).
    const float sweep=(t<2.4f?t-2.4f:std::fmod(t-2.4f,10.f))/2.2f,band_x=cx-total*0.5f-150.f*s+sweep*(total+300.f*s),band=sweep>=0.f && sweep<=1.f?1.f:0.f;
    const std::array<float,4> ember{0.93f,0.50f,0.22f,1.f},bright{1.f,0.86f,0.62f,1.f};
    // The rules: from 28 units outside the word, 150 units long, fading outward (title_fx::RuleImage: smooth along and across), centred
    // where the old 1.6-unit bars were (17 units over the baseline, less 0.8).
    const int32_t rule_image=ov::ImageIndex(*frame,title_fx::RuleImage());
    if(rule_image>=0){const float rule_c=baseline-16.2f*s,inner=total*0.5f+28.f*s,outer=inner+150.f*s;
        for(int side=-1;side<=1;side+=2){const float x0=side<0?cx-outer:cx+inner,x1=side<0?cx-inner:cx+outer,u0=side<0?256.f:0.f;
            frame->quads.push_back({x0,rule_c-4.f*s,x1,rule_c+4.f*s,u0,0,256.f-u0,32,{ember[0],ember[1],ember[2],fade*0.85f*(1.f-0.65f*boxq)},rule_image});}}
    float pen=cx-total*0.5f;
    for(size_t i=0;i<letters;++i){const float centre=pen+widths[i]*0.5f;
        const float g=band*std::exp(-std::pow((centre-band_x)/(60.f*s),2.f));
        ov::TextStyle style=letter;
        for(int c=0;c<3;++c)style.colour[c]=ember[c]+(bright[c]-ember[c])*g;
        style.colour[3]=fade*(1.f-boxq);
        const size_t before=frame->quads.size();
        ov::DrawText(*frame,title_chain,std::u32string_view(&word[i],1),pen,baseline,style);
        // The shadow's quad as a glow: crimson (Thomas, 2026-11-12 08:01: « cramoisi, brûlé »), brighter in the band.
        if(frame->quads.size()==before+2){auto& halo=frame->quads[before];halo.colour={0.72f+0.2f*boxq,0.10f+0.3f*g+0.3f*boxq,0.04f+0.1f*boxq,fade*((0.6f+0.35f*g)*(1.f-boxq)+0.40f*boxq)};
            const float grow=3.f*s*boxq;halo.x0-=grow;halo.y0-=grow;halo.x1+=grow;halo.y1+=grow;}
        pen+=widths[i]+spacing;}
    // The second tranche: the embers and the smoke (the screen layer, over the UI), fading in over 2 s from the word's start (no-title-embers.flag the A/B).
    static const bool no_embers=ModuleFlag(L"no-title-embers.flag");
    // A screen blend over everything DS3's UI drew, so under a page it also colours the page (I-0140 tranche 32's final review: the Load
    // Game list's first two rows' panels R x1.03, G x1.015 against the original, the ring's arc across them). Thomas's choice (2026-11-21
    // 23:07, « option 3 »): kept over the page at 0.3 (`presence`), as before tranche 33 took it off; his ideal (« option 2 ») is the
    // layer drawn under the page, which needs the movies' draw order read first. The layer dropped only while nothing of it shows.
    // FIXED(I-0140 t34 title smoke, 2026-11-22): the ring, embers and smoke kept over a page at 0.3 (its witness at this key's full mark
    //   in 16b_rekindled_overlay.inc). D-0317.
    if(!no_embers){const float strength=std::clamp(t/2.f,0.f,1.f)*presence;
        auto embers=title_fx::Build(width,height,dt,strength,t,quiet>0.f?nullptr:frame.get(),boxq);
        renderer.SetScreenLayer(strength>0.f?std::move(embers):nullptr);}
    // The logo tinted (Thomas, 2026-11-12 02:14, « légèrement colorer Dark Souls III en orangé, comme ma maquette »): a multiply over its
    // letters, a warm cream at the edges, a deeper orange at the centre (the dot stretched over it), with the title's fade.
    // The layer is a multiply over everything DS3's UI drew, so under a page it also coloured the page itself: I-0140 tranche 32 measured
    // the Load Game list's panels and portraits in a band about 400 to 610 px at 1920x1080 (the lower half of its second visible row,
    // its third row whole; the third row's panel at G x0.92 and B x0.86) against the original, the same place in every list. Under a
    // page it now fades out as the word does (`dimq`), leaving the page and the logo the page dims as DS3 draws them; full under a
    // message box (Thomas, 2026-11-12 08:01, kept); with a cover's fade (the last step review's M2). Thomas's earlier « half under a
    // page » (08:01) is what this changes: his answer of 2026-11-21 23:07 (« option 3 ») keeps the tint off under a page.
    // FIXED(I-0140 t32 title tint, 2026-11-21): Title, Load Game page; witness i140-t32-thomas-nat: the Load Game list's band y 400-640 now
    //   x(1.006-1.014, 1.003-1.008, 0.999-1.002) of the original against x(1.003-1.013, 0.92-0.96, 0.85-0.92) before; the faces within 0.7
    //   % in every channel (one list, one run). D-0317.
    const float k=std::clamp(t/2.f,0.f,1.f)*(1.f-dimq)*(1.f-coverq);   // the step review's M1: a cover's own ease (no dip)
    if(k<=0.f)renderer.SetTintLayer(nullptr);   // nothing to multiply: no layer drawn
    else{auto tint=std::make_shared<ov::Frame>();tint->width=width;tint->height=height;tint->images.push_back(title_fx::Dot());tint->images.push_back(title_fx::BurnImage());
        tint->quads.push_back({cx-560.f*s,262.f*s,cx+560.f*s,392.f*s,0,0,0,0,{1.f,0.86f,0.70f,0.55f*k},-1});
        tint->quads.push_back({cx-640.f*s,200.f*s,cx+640.f*s,454.f*s,0,0,32,32,{1.f,0.62f,0.38f,0.45f*k},0});
        tint->quads.push_back({cx-580.f*s,258.f*s,cx+580.f*s,396.f*s,0,0,256,64,{0.42f,0.26f,0.16f,0.70f*k*(1.f-boxq)},1});   // the burn, brown-black; off under a box (its text) and a page (k)
        renderer.SetTintLayer(std::move(tint));}
    // FIXED-END(I-0140 t32 title tint)
    renderer.SetOverlay(std::move(frame));return true;}
// The engine thread's step, after the UI's frame is prepared. A failure turns the overlay off for the session with one row (R12a's
// final review L1: an optional overlay never ends the native frame).
bool step_failed{};
// I-0138 tranche 6 (a test tool: tone-look-keys.flag, 04 NativeToneLookRequested): a line of text at the top right for 2.5 s after
// a key changed the tone map's look or knee, in the titles' font once the title read it (none before: the journal's row alone).
// Only while no other screen of the overlay shows; true while it draws. I-0144 tranche 1 step 8: rt-ao-keys.flag's label too
// (04 FollowRtAoKeys).
bool BuildTestLabel(uint32_t width,uint32_t height) {
    static const bool keys=ModuleFlag(L"tone-look-keys.flag") || ModuleFlag(L"rt-ao-keys.flag");if(!keys)return false;   // the final review's L1: no lock taken in play without the flag
    static bool shown{};std::string text;uint64_t tick{};
    {const std::lock_guard hold(native_test_label_lock);if(native_test_label_tick){text=native_test_label;tick=native_test_label_tick;}}
    const bool wanted=tick && TickAge(tick,GetTickCount64())<2500 && fonts[0].cache && width && height;
    if(!wanted){if(shown){shown=false;renderer.SetOverlay(nullptr);}return false;}
    auto frame=std::make_shared<ov::Frame>();frame->width=width;frame->height=height;const float s=float(height)/720.f;
    ov::TextStyle style;style.pixels=std::round(22.f*s);style.scale=s;style.colour={1.f,0.95f,0.8f,1.f};style.shadow.on=true;style.shadow.distance=0;
    style.shadow.blur=uint32_t(ov::GlyphCache::kPad);style.shadow.alpha=1.f;
    const float right=float(width)-20.f*s,left=right-700.f*s;   // at the top right, clear of the HUD's bars
    frame->quads.push_back({left,16.f*s,right,58.f*s,0,0,0,0,{0.f,0.f,0.f,0.6f},-1});
    ov::DrawText(*frame,*fonts[0].cache,ov::Utf8(text.c_str()),left+12.f*s,46.f*s,style);
    shown=true;renderer.SetOverlay(std::move(frame));return true;}
void Step(uint32_t width,uint32_t height) noexcept {
    title_crackle::Resume();   // R12e: the crackle held under the page
    if(!Enabled() || step_failed)return;
    // I-0132 R12e: once the precompile screen is over (and no test), the title screen only: the fonts read only while the title's logo
    // shows (a font's parse is 90 to 120 ms on the engine thread: at the title, never in play).
    const uint64_t logo=rekindled_title_logo_tick.load(std::memory_order_relaxed);
    // R12h (the final review's L2): the body family read only while the page is up, not during a warm start's pending first seconds.
    const bool title_only=!TestRequested() && (precompile_screen_over || !precompile_page_shown),at_title=logo && TickAge(logo,GetTickCount64())<kTitleGraceMs;
    try{
        {static bool said{};if(!said){said=true;char row[96]{};sprintf_s(row,"{\"event\":\"native_overlay_engine_thread\",\"thread\":%lu}\n",GetCurrentThreadId());Log(row);}}
        if(!observer_refused.load(std::memory_order_relaxed) && (!title_only || at_title))ReadFonts(title_only);
        if(TestRequested())FindPieces();   // the final review's L1: the menu pieces only for the overlay test
        // I-0132 R12d: the precompile screen first; then the overlay test, or R12e's title screen.
        // The step review's L1: R12e's title only once the page is over (never before it, even while the output is 0x0 or the first
        // 3 s run: a warm start's work is over within about 1 s); the overlay test as before.
        if(!BuildPrecompileScreen(width,height)){if(TestRequested())BuildTest(width,height);else if(precompile_screen_over && !BuildTitleScreen(width,height))BuildTestLabel(width,height);}
        // The counters' rows while a screen can show (the step review's L6: none in play).
        // The tint layer's counts too (the final review's Low).
        static uint64_t frames{};if((!title_only || at_title) && (++frames%600)==0){const auto c=renderer.TakeOverlayCounts(),screen=renderer.TakeScreenLayerCounts(),tint=renderer.TakeTintLayerCounts();char row[800]{};
            sprintf_s(row,"{\"event\":\"native_overlay\",\"frames\":%llu,\"quads\":%llu,\"uploads\":%llu,\"upload_bytes\":%llu,\"refused\":%llu,\"skipped_size\":%llu,\"stale_blocks\":%llu,\"screen_quads\":%llu,\"screen_frames\":%llu,\"screen_refused\":%llu,\"screen_skipped_size\":%llu,\"tint_quads\":%llu,\"tint_frames\":%llu,\"tint_refused\":%llu,\"tint_skipped_size\":%llu,\"missing_glyphs\":%u}\n",
                (unsigned long long)c.frames,(unsigned long long)c.quads,(unsigned long long)c.uploads,(unsigned long long)c.upload_bytes,(unsigned long long)c.refused,
                (unsigned long long)c.skipped_size,(unsigned long long)c.stale_blocks,(unsigned long long)screen.quads,(unsigned long long)screen.frames,(unsigned long long)screen.refused,(unsigned long long)screen.skipped_size,
                (unsigned long long)tint.quads,(unsigned long long)tint.frames,(unsigned long long)tint.refused,(unsigned long long)tint.skipped_size,Missing());Log(row);
            uint32_t refused{};for(auto& slot:fonts)if(slot.cache)refused+=slot.cache->Refused();   // the step review's L3: a full atlas said
            static std::string failure_said;const auto failure=renderer.OverlayFailure();
            if(refused || (!failure.empty() && failure!=failure_said)){std::string text=failure.substr(0,160);for(auto& ch:text)if(ch=='"' || ch=='\\' || static_cast<unsigned char>(ch)<32 || static_cast<unsigned char>(ch)>126)ch='?';
                char more[320]{};sprintf_s(more,"{\"event\":\"native_overlay_state\",\"refused_glyphs\":%u,\"failure\":\"%s\"}\n",refused,text.c_str());Log(more);failure_said=failure;}}
    }catch(const std::exception& e){step_failed=true;precompile_screen_over=true;input_focus::EndPageBlock();try{page_fx::Release();}catch(...){}   /* the second step review's L3: freed too */ renderer.SetOverlay(nullptr);renderer.SetScreenLayer(nullptr);renderer.SetTintLayer(nullptr);char text[121]{};   // no allocation here (Step is noexcept); R12h's L7: no page, no block
        const char* what=e.what();for(size_t k=0;what && what[k] && k<120;++k){const char ch=what[k];text[k]=(ch=='"' || ch=='\\' || static_cast<unsigned char>(ch)<32 || static_cast<unsigned char>(ch)>126)?'?':ch;}
        char row[200]{};sprintf_s(row,"{\"event\":\"native_overlay_state\",\"step_failed\":\"%s\"}\n",text);Log(row);}
    catch(...){step_failed=true;precompile_screen_over=true;input_focus::EndPageBlock();try{page_fx::Release();}catch(...){}   /* the second step review's L3: freed too */ renderer.SetOverlay(nullptr);renderer.SetScreenLayer(nullptr);renderer.SetTintLayer(nullptr);Log("{\"event\":\"native_overlay_state\",\"step_failed\":\"unknown\"}\n");}}
}
