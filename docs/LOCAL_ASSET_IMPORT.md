# Optional local NoQuarter asset import

The official PARAZIT-Mod release must not redistribute NoQuarter PK3 media
unless the relevant rights holder provides a verifiable license or permission.
For users who already have a NoQuarter client PK3, this tool can produce a
separate local overlay without changing the source checkout:

```powershell
python build-tools/import_nq_assets.py "C:\path\to\nq_v1.2.9_3.pk3"
```

By default, the generated `parazit-local-nq.pk3` is written under the user's
home directory at `.parazit-mod/local-assets/`. A different output path can be
selected with `--output`, but it must remain outside the PARAZIT-Mod checkout.
The output contains byte-identical copies of selected Bazooka/Panzerfaust
assets, their original model texture paths, aliases for PARAZIT's existing
asset paths, and an attribution/provenance notice. PARAZIT weapon scripts are
not imported or changed.

The generated archive is ignored by Git and is not read by CI or official
release packaging. Install it only for personal local use and only if permitted
by the source asset terms. The NoQuarter readme says use of files within its
PK3s is prohibited without consent; this tool does not provide that consent or
grant redistribution rights. Do not upload, commit, or redistribute the
generated archive.

The importer has not been executed against a user-supplied PK3 in this audit;
no visual or gameplay validation is claimed.

## Original fallback assets

Original PARAZIT-generated Bazooka fallback assets recovered from project
commit `c75e967` are preserved under
`build-tools/fallback-assets/nq-free-bazooka/`. They use original generated
geometry, texture, icon, and synthesized audio, while the fallback weapon
definition references stock Enemy Territory animation/hands/flash assets
already supplied by the user's game installation. These are separate from and
do not overwrite the current NoQuarter-derived files in `pak/`.

The fallback files are preserved as a source for release packaging work; they
have not yet been wired into the release PK3. The Stable release remains blocked
until all unverified third-party assets in the package are excluded or replaced
and package validation confirms the final contents.
