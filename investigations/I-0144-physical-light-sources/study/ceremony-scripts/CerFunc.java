// in-memory only (-readOnly, never saved): for each address, find its RUNTIME_FUNCTION in .pdata, disassemble from the begin, create the function, export C and asm.
// args: out_dir, addr...
// @category DS3
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;

public class CerFunc extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        Path out = Paths.get(args[0]);
        Files.createDirectories(out);
        List<String> report = new ArrayList<>();
        Memory mem = currentProgram.getMemory();
        long base = currentProgram.getImageBase().getOffset();
        MemoryBlock pd = mem.getBlock(".pdata");
        int n = (int) (pd.getSize() / 12);
        byte[] buf = new byte[(int) pd.getSize()];
        pd.getBytes(pd.getStart(), buf);
        DecompInterface dc = new DecompInterface();
        dc.toggleCCode(true);
        dc.openProgram(currentProgram);
        try {
            for (int k = 1; k < args.length; k++) {
                long t = Long.parseUnsignedLong(args[k], 16);
                long rva = t - base;
                long b0 = -1, e0 = -1;
                for (int i = 0; i < n; i++) {
                    long bg = u32(buf, i * 12), en = u32(buf, i * 12 + 4);
                    if (rva >= bg && rva < en) { b0 = bg; e0 = en; break; }
                }
                if (b0 < 0) { report.add(args[k] + " no pdata"); continue; }
                Address e = toAddr(base + b0);
                Address end = toAddr(base + e0 - 1);
                report.add(args[k] + " pdata " + Long.toHexString(base + b0) + ".." + Long.toHexString(base + e0));
                Function old = getFunctionContaining(e);
                if (old != null) removeFunction(old);
                clearListing(e, end);
                new DisassembleCommand(e, null, true).applyTo(currentProgram, monitor);
                if (getFunctionAt(e) == null) new CreateFunctionCmd(e).applyTo(currentProgram, monitor);
                Function f = getFunctionAt(e);
                if (f == null) { report.add(args[k] + " no function"); continue; }
                DecompileResults r = dc.decompileFunction(f, 240, monitor);
                String name = Long.toHexString(base + b0);
                if (r.decompileCompleted() && r.getDecompiledFunction() != null)
                    Files.write(out.resolve(name + ".c"), r.getDecompiledFunction().getC().getBytes(StandardCharsets.UTF_8));
                StringBuilder asm = new StringBuilder();
                InstructionIterator it = currentProgram.getListing().getInstructions(new AddressSet(e, end), true);
                while (it.hasNext()) { Instruction ins = it.next(); asm.append(ins.getAddress()).append("  ").append(ins).append('\n'); }
                Files.write(out.resolve(name + ".asm.txt"), asm.toString().getBytes(StandardCharsets.UTF_8));
                report.add(name + " body=" + f.getBody());
            }
        } finally { dc.dispose(); }
        Files.write(out.resolve("report.txt"), report, StandardCharsets.UTF_8);
    }
    static long u32(byte[] b, int o) { return (b[o] & 0xffL) | ((b[o + 1] & 0xffL) << 8) | ((b[o + 2] & 0xffL) << 16) | ((b[o + 3] & 0xffL) << 24); }
}
