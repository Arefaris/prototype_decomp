// List symbols whose name matches a pattern (one pattern per line in a file), with their addresses.
// Usage: python tools/ghidra/ghidra.py run FindSymbols.java @<list.txt> --readonly
// @category prototype_decomp

import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.SymbolIterator;
import ghidra.program.model.symbol.SymbolTable;

public class FindSymbols extends GhidraScript
{
	@Override
	public void run() throws Exception
	{
		String[] args = getScriptArgs();
		List<String> lines = Files.readAllLines(Path.of(args[0].substring(1)));
		SymbolTable symbols = currentProgram.getSymbolTable();
		for (String pattern : lines)
		{
			pattern = pattern.trim();
			if (pattern.isEmpty())
			{
				continue;
			}
			// The iterator walks every symbol; match on the name text
			SymbolIterator iter = symbols.getSymbolIterator(pattern, true);
			int shown = 0;
			while (iter.hasNext() && shown < 40)
			{
				var symbol = iter.next();
				println(String.format("%s @ %s", symbol.getName(true), symbol.getAddress()));
				++shown;
			}
			if (shown == 0)
			{
				println(String.format("(no symbol matching %s)", pattern));
			}
		}
	}
}