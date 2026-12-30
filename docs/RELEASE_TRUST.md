# Windows release trust

The Windows workbench package contains two executable payloads: the Pytyliki desktop executable and the native workbench CLI. The desktop release workflow can Authenticode-sign both files before packaging them, then attest the resulting ZIP with GitHub build provenance.

## Configure signing

Create these repository Actions secrets:

- `WINDOWS_SIGNING_CERT_BASE64`: Base64-encoded PFX containing a trusted code-signing certificate and private key.
- `WINDOWS_SIGNING_CERT_PASSWORD`: password for the PFX.

Optional Actions variable: `WINDOWS_SIGNING_TIMESTAMP_URL` (default: `http://timestamp.digicert.com`).

Generate Base64 locally with PowerShell:

```powershell
[Convert]::ToBase64String([IO.File]::ReadAllBytes(".\publisher.pfx"))
```

Add the values under **Settings → Secrets and variables → Actions**. Never commit certificate material or its password. The workflow exposes signing secrets only for version-tag builds. It signs the executable and CLI before the ZIP is created; changing either file afterward invalidates its signature.

The helper validates the certificate validity period and Code Signing EKU, imports the certificate temporarily into the current-user certificate store, signs with SHA-256 and an RFC 3161 timestamp, verifies the signature, then removes the temporary certificate and PFX. If the secrets are absent, signing is skipped and the artifacts remain unsigned.

## Verify a release

After extracting the ZIP:

```powershell
Get-AuthenticodeSignature .\Pytyliki-Workbench.exe | Format-List Status, StatusMessage, SignerCertificate
Get-AuthenticodeSignature .\bin\pytyliki-workbench-cli.exe | Format-List Status, StatusMessage, SignerCertificate
```

Verify the ZIP's GitHub provenance:

```powershell
gh attestation verify .\Pytyliki-Workbench-windows-x64.zip -R Ivan-VHS/Pytyliki
```

A signature identifies the publisher; an attestation links the artifact to the source and workflow. Neither is a malware verdict, disables antivirus scanning, or guarantees that SmartScreen will stop warning about a new or uncommon download.
