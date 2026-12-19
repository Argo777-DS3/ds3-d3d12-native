// The handover kit (D-0367): applies the project's names and head comments to a fresh project of the user's own executable.
// Arguments: <names.tsv> <report.txt> <sha256>. The program's SHA-256 must be the pinned one (kit/TARGET.json). names.tsv: a
// header, then rows « address<TAB>name<TAB>role<TAB>source », address a virtual address in hex without 0x (image base
// 0x140000000). Every row is validated before any is applied. A row whose address holds no function after the auto-analysis
// gets one created there (disassembled first; the project named only function entries, D-0269); a row that still has none is
// counted as missing. Writes nothing outside the project but the report.
// @category DS3.Kit

import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Bookmark;
import ghidra.program.model.listing.BookmarkManager;
import ghidra.program.model.listing.BookmarkType;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;

public class KitApplyNames extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 3) throw new IllegalArgumentException("Expected <names.tsv> <report.txt> <sha256>");
        String sha = currentProgram.getExecutableSHA256();
        if (sha == null || !sha.equalsIgnoreCase(args[2]))
            throw new IllegalStateException("Not the pinned executable: SHA-256 " + sha + ", expected " + args[2]);
        List<String> lines = Files.readAllLines(Paths.get(args[0]), StandardCharsets.UTF_8);
        if (lines.isEmpty() || !lines.get(0).equals("address\tname\trole\tsource"))
            throw new IllegalArgumentException("Not a names file: " + args[0]);

        // 1. Every row checked first: a malformed or duplicated row stops the script before anything is written.
        Set<String> seen = new HashSet<>();
        int rows = 0;
        for (int i = 1; i < lines.size(); i++) {
            String line = lines.get(i);
            if (line.isBlank()) continue;
            String[] f = line.split("\t", -1);
            if (f.length != 4 || !f[0].matches("[0-9a-f]{9}") || !f[1].matches("[A-Za-z_][A-Za-z0-9_]{0,200}"))
                throw new IllegalArgumentException("Malformed row " + (i + 1) + " of the names file: " + line);
            if (!seen.add(f[0])) throw new IllegalArgumentException("Address named twice in the names file: " + f[0]);
            rows++;
        }
        if (rows == 0) throw new IllegalArgumentException("The names file has no row: " + args[0]);

        // 2. The names.
        int named = 0, created = 0, inside = 0, missing = 0;
        StringBuilder misses = new StringBuilder();
        Map<Address, AddressSet> before = bodies();
        for (int i = 1; i < lines.size(); i++) {
            String line = lines.get(i);
            if (line.isBlank()) continue;
            String[] f = line.split("\t", -1);
            Address a = toAddr(Long.parseLong(f[0], 16));
            if (a == null || !currentProgram.getMemory().contains(a)) { missing++; misses.append(f[0]).append(" outside memory\n"); continue; }
            Function fn = getFunctionAt(a);
            if (fn == null) {
                Function container = getFunctionContaining(a);
                if (getInstructionAt(a) == null) disassemble(a);
                fn = createFunction(a, null);
                if (fn != null) {
                    created++;
                    if (container != null) {
                        inside++; misses.append(f[0]).append(" created inside ").append(container.getEntryPoint()).append("\n");
                        mark(a, "DS3.Kit.inside", "created inside " + container.getEntryPoint());
                        mark(container.getEntryPoint(), "DS3.Kit.split", "split by " + a);
                    }
                }
            }
            if (fn == null) { missing++; misses.append(f[0]).append(" no function\n"); continue; }
            try {
                fn.setName(f[1], SourceType.USER_DEFINED);
            } catch (Exception e) {
                missing++; misses.append(f[0]).append(" name refused: ").append(e.getMessage()).append("\n"); continue;
            }
            setPlateComment(a, f[2] + "\nSource: " + f[3]);
            named++;
        }
        analyzeChanges(currentProgram);   // the analysis of the new code inside the comparison, not after the script
        markChanged(before);
        String report = "named=" + named + " created=" + created + " (inside another " + inside + ") missing=" + missing + " of " + rows + "\n" + misses;
        Files.writeString(Paths.get(args[1]), report, StandardCharsets.UTF_8);
        println("KitApplyNames " + report.split("\n")[0]);
    }

    // The kit's marks in the project (bookmarks of type Note, kept by a -Reuse run and read by KitExportCited): DS3.Kit.inside on
    // a function created inside another, DS3.Kit.split on every function whose body a creation changed. A second mark of the same
    // category is appended to the first.
    private void mark(Address at, String category, String note) {
        BookmarkManager bm = currentProgram.getBookmarkManager();
        Bookmark old = bm.getBookmark(at, BookmarkType.NOTE, category);
        String c = old == null ? note : old.getComment().contains(note) ? old.getComment() : old.getComment() + ", " + note;
        bm.setBookmark(at, BookmarkType.NOTE, category, c);
    }

    private Map<Address, AddressSet> bodies() {
        Map<Address, AddressSet> m = new HashMap<>();
        for (Function g : currentProgram.getFunctionManager().getFunctions(true)) m.put(g.getEntryPoint(), new AddressSet(g.getBody()));
        return m;
    }

    private void markChanged(Map<Address, AddressSet> before) {
        for (Map.Entry<Address, AddressSet> e : before.entrySet()) {
            Function g = getFunctionAt(e.getKey());
            if (g == null || !e.getValue().hasSameAddresses(g.getBody())) mark(e.getKey(), "DS3.Kit.split", "body changed by a creation");
        }
    }
}
