// read-only: search .text for a masked byte pattern. args: out, hexpattern (with ?? wildcards), context bytes
// @category DS3
import java.nio.file.*;
import java.util.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;

public class CerPat extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        String s0 = a[1].trim(); String[] toks = new String[s0.length() / 2]; for (int q = 0; q < toks.length; q++) toks[q] = s0.substring(2 * q, 2 * q + 2);
        byte[] pat = new byte[toks.length], mask = new byte[toks.length];
        for (int i = 0; i < toks.length; i++) {
            if (toks[i].equals("??")) { pat[i] = 0; mask[i] = 0; }
            else { pat[i] = (byte) Integer.parseInt(toks[i], 16); mask[i] = (byte) 0xff; }
        }
        int ctx = a.length > 2 ? Integer.parseInt(a[2]) : 16;
        Memory mem = currentProgram.getMemory();
        List<String> rows = new ArrayList<>();
        for (MemoryBlock b : mem.getBlocks()) {
            if (!b.isInitialized() || !b.isExecute()) continue;
            Address cur = b.getStart();
            while (cur != null && cur.compareTo(b.getEnd()) <= 0) {
                Address f = mem.findBytes(cur, b.getEnd(), pat, mask, true, monitor);
                if (f == null) break;
                byte[] c = new byte[toks.length + ctx];
                try { mem.getBytes(f, c); } catch (Exception e) { }
                StringBuilder sb = new StringBuilder();
                for (byte x : c) sb.append(String.format("%02x ", x & 0xff));
                rows.add(f + "\t" + sb);
                cur = f.add(1);
                if (rows.size() > 3000) break;
            }
        }
        Files.write(Paths.get(a[0]), rows);
    }
}
