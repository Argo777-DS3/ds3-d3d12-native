// The handover kit (D-0367): exports the functions the project's documents cite, under the file names the documents link
// (DS3-1152-F-<RVA>.c, .asm.txt, .xrefs.txt, the formats of the private repository's decompiled/ folder).
// Arguments: <cited.txt> <output folder> <sha256> <timeout seconds>. The program's SHA-256 must be the pinned one. cited.txt:
// rows « RVA<TAB>kind », RVA 8 hex digits, kind static, changed or encrypted. An encrypted function (its body encrypted on disk,
// D-0272) is not exported: its bytes on disk are not its code. A changed function (partly patched by the protection at run time,
// I-0133) is exported as it is on disk and flagged. A cited address where no function starts gets one created (disassembled
// first); if none can be, nothing is exported under its name (never a neighbour's code). A decompilation that still meets bytes
// Ghidra cannot decode (halt_baddata) is exported and flagged. status.tsv lists every row. Writes only into the output folder.
// @category DS3.Kit

import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.*;
import ghidra.program.model.listing.Bookmark;
import ghidra.program.model.symbol.Reference;

public class KitExportCited extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 4) throw new IllegalArgumentException("Expected <cited.txt> <output folder> <sha256> <timeout seconds>");
        String sha = currentProgram.getExecutableSHA256();
        if (sha == null || !sha.equalsIgnoreCase(args[2]))
            throw new IllegalStateException("Not the pinned executable: SHA-256 " + sha + ", expected " + args[2]);
        int timeout = Integer.parseInt(args[3]);
        List<String> lines = Files.readAllLines(Paths.get(args[0]), StandardCharsets.UTF_8);
        int rows = 0;
        for (String line : lines) {
            if (line.isBlank() || line.startsWith("#")) continue;
            String[] f = line.split("\t", -1);
            if (f.length != 2 || !f[0].matches("[0-9A-F]{8}") || !(f[1].equals("static") || f[1].equals("changed") || f[1].equals("encrypted")))
                throw new IllegalArgumentException("Malformed cited row: " + line);
            rows++;
        }
        if (rows == 0) throw new IllegalArgumentException("The cited list has no row: " + args[0]);
        Path out = Paths.get(args[1]);
        Files.createDirectories(out);
        StringBuilder status = new StringBuilder("id\tkind\tresult\tname\n");
        int exported = 0, skipped = 0, absent = 0, baddata = 0, created = 0;
        Address base = currentProgram.getImageBase();
        // 1. Every missing function created first, so that no body is exported before a creation inside it changes it. A creation
        //    inside another function, and every function whose body a creation changed, is marked in the project itself (the
        //    bookmarks KitApplyNames sets too), so that a later run with -Reuse flags it too.
        Map<Address, AddressSet> before = bodies();
        for (String line : lines) {
            if (line.isBlank() || line.startsWith("#")) continue;
            String[] f = line.split("\t", -1);
            if (f[1].equals("encrypted")) continue;
            Address a = base.add(Long.parseLong(f[0], 16));
            if (getFunctionAt(a) != null || !currentProgram.getMemory().contains(a)) continue;
            Function container = getFunctionContaining(a);
            if (getInstructionAt(a) == null) disassemble(a);
            Function fn = createFunction(a, null);
            if (fn == null) continue;
            created++;
            if (container != null) {
                mark(a, "DS3.Kit.inside", "created inside " + container.getEntryPoint());
                mark(container.getEntryPoint(), "DS3.Kit.split", "split by " + a);
            }
        }
        analyzeChanges(currentProgram);   // the analysis of the new code inside the comparison, not after the script
        markChanged(before);
        DecompInterface ifc = new DecompInterface();
        try {
            ifc.toggleCCode(true);
            ifc.toggleSyntaxTree(true);
            if (!ifc.openProgram(currentProgram)) throw new IllegalStateException("Decompiler open failed");
            for (String line : lines) {
                if (line.isBlank() || line.startsWith("#")) continue;
                String[] f = line.split("\t", -1);
                String id = "DS3-1152-F-" + f[0];
                String kind = f[1];
                if (kind.equals("encrypted")) { status.append(id).append("\tencrypted\tnot exported\t\n"); skipped++; continue; }
                Address a = base.add(Long.parseLong(f[0], 16));
                Function fn = getFunctionAt(a);
                if (fn == null) {
                    Function around = getFunctionContaining(a);
                    status.append(id).append("\t").append(kind).append("\tno function")
                        .append(around != null ? " (inside " + around.getEntryPoint() + ")" : "").append("\t\n");
                    absent++; continue;
                }

                StringBuilder refs = new StringBuilder();
                for (Reference r : getReferencesTo(fn.getEntryPoint()))
                    refs.append(r.getFromAddress()).append(" ").append(r.getReferenceType()).append("\n");
                Files.writeString(out.resolve(id + ".xrefs.txt"), refs.toString(), StandardCharsets.UTF_8);

                StringBuilder asm = new StringBuilder();
                InstructionIterator it = currentProgram.getListing().getInstructions(fn.getBody(), true);
                while (it.hasNext()) {
                    Instruction ins = it.next();
                    asm.append(ins.getAddress()).append("  ").append(ins.toString()).append("\n");
                }
                Files.writeString(out.resolve(id + ".asm.txt"), asm.toString(), StandardCharsets.UTF_8);

                DecompileResults res = ifc.decompileFunction(fn, timeout, monitor);
                boolean done = res.decompileCompleted() && res.getDecompiledFunction() != null;
                String c = "/* " + id + " entry=" + fn.getEntryPoint() + " name=" + fn.getName() + " completed=" + done
                    + (kind.equals("changed") ? " patched_at_run_time=true" : "") + " */\n\n"
                    + (done ? res.getDecompiledFunction().getC() : "/* " + res.getErrorMessage() + " */\n");
                Files.writeString(out.resolve(id + ".c"), c, StandardCharsets.UTF_8);
                boolean bad = c.contains("halt_baddata");
                if (bad) baddata++;
                String result = !done ? "failed" : bad ? "baddata" : kind.equals("changed") ? "ok, patched at run time" : "ok";
                for (Bookmark b : currentProgram.getBookmarkManager().getBookmarks(fn.getEntryPoint()))
                    if (b.getCategory().startsWith("DS3.Kit.")) result += ", " + b.getComment();   // created inside, split by, body changed
                status.append(id).append("\t").append(kind).append("\t").append(result).append("\t").append(fn.getName()).append("\n");
                exported++;
            }
        } finally {
            ifc.dispose();
        }
        Files.writeString(out.resolve("status.tsv"), status.toString(), StandardCharsets.UTF_8);
        println("KitExportCited exported=" + exported + " created=" + created + " encrypted_skipped=" + skipped + " no_function=" + absent + " baddata=" + baddata);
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
