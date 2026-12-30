# Public C headers

This directory is the stable staging location for exported Pytyliki headers. Current C11 modules keep their public headers beside implementations under `src/` for compatibility with existing include paths and ABI consumers. New externally supported headers should be introduced here together with an explicit CMake install/export rule.
