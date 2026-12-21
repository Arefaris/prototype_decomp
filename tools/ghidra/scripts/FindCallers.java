// List the functions that reference the given addresses (callers, data uses), one address per line in a file.
// Usage: python tools/ghidra/ghidra.py run FindCallers.java @<list.txt> --readonly
// @category prototype_decomp

import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

public class FindCallers extends GhidraScript
{
	@Override
	public void run() throws Exception
	{
		String[] args = getScriptArgs();
		List<String> lines = Files.readAllLines(Path.of(args[0].substring(1)));
		for (String line : lines)
		{
			line = line.trim();
			if (line.isEmpty())
			{
				continue;
			}
			Address addr = toAddr(Long.decode(line));
			for (var ref : getReferencesTo(addr))
			{
				Address from = ref.getFromAddress();
				Function caller = getFunctionContaining(from);
				println(String.format("%s <- %s (%s:%s)", line, caller != null ? caller.getName(true) : "?",
					from.toString(), ref.getReferenceType().getName()));
			}
		}
	}
}