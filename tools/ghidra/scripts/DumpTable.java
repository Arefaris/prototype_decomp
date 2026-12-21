// Dump pointer-sized words around an address, resolved to names: <addr> <count> or @file with one "addr count" per line.
// Usage: python tools/ghidra/ghidra.py run DumpData.java @<list.txt> --readonly
// @category prototype_decomp

import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.DataUtilities;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;

public class DumpTable extends GhidraScript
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
			String[] parts = line.split("\\s+");
			Address addr = toAddr(Long.decode(parts[0]));
			int count = parts.length > 1 ? Integer.parseInt(parts[1]) : 16;
			for (int i = 0; i < count; ++i)
			{
				Address at = addr.add((long) i * 4);
				int[] raw = currentProgram.getMemory().getBytes(at, 4);
				long value = (raw[0] & 0xffL) | ((raw[1] & 0xffL) << 8) | ((raw[2] & 0xffL) << 16) | ((raw[3] & 0xffL) << 24);
				Function f = getFunctionAt(at);
				println(String.format("%08X: %08X %s", at.getOffset(), value, f != null ? f.getName(true) : ""));
			}
		}
	}
}
