# CROWN//FOUR bundle verification

Use `python tools/validate_crown_four_bundle.py PATH/TO/BUNDLE` before
building a local content package. The validator checks the exact v1 manifest,
the 5×5 board and four-move limit, local non-executable assets, path containment,
symlink rejection, permitted extensions, per-file/total size limits and SHA-256.
The privacy contract rejects source photographs, personal identifiers, EXIF
metadata and a required remote runtime.

The command uses only the Python standard library and is suitable for offline
release lanes. It does not generate or modify game art; it validates packaged
files and refuses unsafe bundles.
