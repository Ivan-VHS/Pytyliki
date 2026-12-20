# hex-diff — bounded read-only binary comparison

\`pytyliki-hex-diff\` compares two files as byte streams. It never writes to either input, creates a patch, or attempts to repair data.

## Usage

\`\`\`sh
pytyliki-hex-diff original.bin candidate.bin
pytyliki-hex-diff original.bin candidate.bin --max-rows 200
\`\`\`

The default output cap is 64 differing offsets; the allowed cap is 0–10,000. The comparison always scans both inputs completely, including when the display cap is reached.

Each row contains the byte offset and the two values. A length mismatch is represented explicitly as \`EOF\` on the shorter side.

## Exit codes

- \`0\`: the streams are identical.
- \`1\`: one or more bytes differ.
- \`2\`: invalid arguments, open/read/write/close failure, or an unrepresentable stream offset.

## Implementation boundaries

- C11, buffered streaming, fixed 4 KiB buffers and no input-sized allocation.
- Read-only file handles (\`rb\`); no shell invocation, mmap, privileged operation or temporary output file.
- The library API accepts already-open streams, which makes failure and boundary cases testable without filesystem-specific fixtures.
- This utility is a recovered ToolNG/Kloz candidate now implemented in Pytyliki. Its implementation status is separate from the remaining historical candidate inventory.
