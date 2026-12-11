// read-only: raw scan of all initialized blocks for rel32 (disp32 at any offset) landing on given addresses; and 'B8 imm32' style abs values
// args: out, addr...
// @category DS3
import java.nio.file.*;
import java.util.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;

public class CerRel extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        List<String> rows = new ArrayList<>();
        Memory mem = currentProgram.getMemory();
        Set<Long> targets = new HashSet<>();
        for (int i = 1; i < args.length; i++) targets.add(Long.parseUnsignedLong(args[i], 16));
        for (MemoryBlock b : mem.getBlocks()) {
            if (!b.isInitialized() || !b.isExecute()) continue;
            long start = b.getStart().getOffset();
            int size = (int) Math.min(b.getSize(), 0x7fffffffL);
            byte[] buf = new byte[size];
            b.getBytes(b.getStart(), buf);
            for (int i = 0; i + 4 <= size; i++) {
                int d = (buf[i] & 0xff) | ((buf[i + 1] & 0xff) << 8) | ((buf[i + 2] & 0xff) << 16) | ((buf[i + 3] & 0xff) << 24);
                long t = start + i + 4 + d;
                if (targets.contains(t)) {
                    rows.add(Long.toHexString(t) + "\t" + Long.toHexString(start + i) + "\t" + b.getName());
                }
            }
        }
        Files.write(Paths.get(args[0]), rows);
    }
}
