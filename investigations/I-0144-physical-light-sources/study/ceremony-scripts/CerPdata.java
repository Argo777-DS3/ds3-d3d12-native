// read-only: list .pdata RUNTIME_FUNCTION entries in an address range with size. args: out, lo, hi
// @category DS3
import java.nio.file.*;
import java.util.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.mem.*;

public class CerPdata extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        long base = currentProgram.getImageBase().getOffset();
        long lo = Long.parseUnsignedLong(a[1], 16) - base, hi = Long.parseUnsignedLong(a[2], 16) - base;
        MemoryBlock pd = currentProgram.getMemory().getBlock(".pdata");
        byte[] buf = new byte[(int) pd.getSize()];
        pd.getBytes(pd.getStart(), buf);
        List<String> rows = new ArrayList<>();
        for (int i = 0; i + 12 <= buf.length; i += 12) {
            long bg = u32(buf, i), en = u32(buf, i + 4);
            if (bg >= lo && bg < hi) rows.add(Long.toHexString(base + bg) + "\t" + Long.toHexString(en - bg));
        }
        Files.write(Paths.get(a[0]), rows);
    }
    static long u32(byte[] b, int o) { return (b[o] & 0xffL) | ((b[o + 1] & 0xffL) << 8) | ((b[o + 2] & 0xffL) << 16) | ((b[o + 3] & 0xffL) << 24); }
}
