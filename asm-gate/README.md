# Pytyliki x86-64 assembly release gate

This gate verifies a freestanding x86-64 PIE assembly probe in two isolated
build directories, checks ELF hardening/CET metadata, compares the executable
byte-for-byte, and produces a SHA-256 manifest. Release tags additionally
require an armored GPG detached signature pinned to a configured fingerprint.

The `.ptl` target contract is validated by the existing KREMNIY frontend. The
current Pytyliki `.ptl` frontend is a bounded structural/contract validator; it
does not generate the assembly object code. The `.S` files are assembled by the
host toolchain and contain no libc or dynamic-loader dependency.

## Local run

From the repository root:

```sh
bash asm-gate/tests/test_scripts.sh

root="$PWD"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
export LC_ALL=C TZ=UTC SOURCE_DATE_EPOCH=1735689600
umask 022

build_pass() {
  out="$1"
  mkdir -p "$out"
  cc -m64 -c -fno-pie -fno-ident -fno-common -g0 \
    -fno-asynchronous-unwind-tables -fno-unwind-tables \
    -ffile-prefix-map="$root"=. "$root/asm-gate/src/entry_linux.S" \
    -o "$out/entry_linux.o"
  cc -m64 -c -fno-pie -fno-ident -fno-common -g0 \
    -fno-asynchronous-unwind-tables -fno-unwind-tables \
    -ffile-prefix-map="$root"=. "$root/asm-gate/src/kernel_add.S" \
    -o "$out/kernel_add.o"
  ld -m elf_x86_64 -pie --no-dynamic-linker --entry=_start \
    --build-id=sha1 -z noexecstack -z relro -z now -z ibt -z shstk -z text \
    --gc-sections --fatal-warnings \
    "$out/entry_linux.o" "$out/kernel_add.o" -o "$out/smoke_elf"
  "$root/asm-gate/scripts/verify_elf.sh" "$out/smoke_elf"
  "$out/smoke_elf"
}

build_pass "$work/pass1"
build_pass "$work/pass2"
"$root/asm-gate/scripts/verify_repro.sh" \
  "$work/pass1/smoke_elf" "$work/pass2/smoke_elf"
mkdir -p "$work/dist"
cp "$work/pass1/smoke_elf" "$work/dist/smoke_elf"
"$root/asm-gate/scripts/sha256sums.sh" generate \
  "$work/dist/SHA256SUMS" "$work/dist/smoke_elf"
"$root/asm-gate/scripts/sha256sums.sh" check "$work/dist/SHA256SUMS"
```

For a signed release, import the trusted key, then run:

```sh
GPG_KEY_ID=<release-key-fingerprint> \
  asm-gate/scripts/sign_manifest.sh sign dist/SHA256SUMS dist/SHA256SUMS.asc
EXPECTED_FPR=<trusted-primary-fingerprint> \
  asm-gate/scripts/sign_manifest.sh verify dist/SHA256SUMS dist/SHA256SUMS.asc
```

## CI secret contract

Release-tag runs require all of these repository/environment secrets:

- `RELEASE_GPG_PRIVATE_KEY_B64` — base64-encoded armored or binary private key.
- `RELEASE_GPG_KEY_ID` — signing key fingerprint or key ID.
- `RELEASE_GPG_PASSPHRASE` — passphrase; may be empty for an unprotected CI key.
- `RELEASE_GPG_FPR` — trusted primary-key fingerprint pinned by the verification gate.

Pull requests and non-tag pushes do not need signing secrets. They still build
both passes independently, compare the executable bytes and verify the hash
manifest. No unsigned artifact is accepted as a signed release.
