// read-only: search memory for 8-byte absolute / 4-byte RVA values of given function entries; print hits with context
// args: out, addr...
// @category DS3
import java.nio.file.*;
import java.util.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;

public class CerBytes extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        List<String> rows = new ArrayList<>();
        Memory mem = currentProgram.getMemory();
        long base = currentProgram.getImageBase().getOffset();
        for (int i = 1; i < args.length; i++) {
            long a = Long.parseUnsignedLong(args[i], 16);
            byte[] abs = new byte[8];
            for (int k = 0; k < 8; k++) abs[k] = (byte) (a >> (8 * k));
            byte[] rva = new byte[4];
            long r = a - base;
            for (int k = 0; k < 4; k++) rva[k] = (byte) (r >> (8 * k));
            for (MemoryBlock b : mem.getBlocks()) {
                if (!b.isInitialized()) continue;
                for (int mode = 0; mode < 2; mode++) {
                    byte[] pat = mode == 0 ? abs : rva;
                    Address cur = b.getStart();
                    while (cur != null && cur.compareTo(b.getEnd()) <= 0) {
                        Address f = mem.findBytes(cur, b.getEnd(), pat, null, true, monitor);
                        if (f == null) break;
                        rows.add(args[i] + "\t" + (mode == 0 ? "abs" : "rva") + "\t" + b.getName() + "\t" + f);
                        cur = f.add(1);
                    }
                }
            }
        }
        Files.write(Paths.get(args[0]), rows);
    }
}
