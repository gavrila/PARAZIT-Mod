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

## Original and independently licensed replacements

The current `pak/` tree uses reproducible PARAZIT-generated Bazooka, BAR,
StG44 and MP34 media. The Panzerfaust is converted from the independently
licensed CC0 source in `third_party/etl_weapons/panzerfaust/`. Rebuild the
replacement media with:

```powershell
python build-tools/generate_original_weapon_media.py
```

Historical original Bazooka fallback files from commit `c75e967` remain
preserved under `build-tools/fallback-assets/nq-free-bazooka/`; they do not
replace or overwrite the current generated set.
