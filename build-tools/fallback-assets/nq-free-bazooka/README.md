# Original PARAZIT Bazooka fallback

These files are original PARAZIT-generated fallback assets recovered from
commit `c75e967` (`assets: add original WWII arsenal media and packaging checks`).
They predate the later NoQuarter Bazooka model/texture imports and were
generated for the project by `build-tools/generate_wwii_arsenal.py`.

The fallback includes the generated world/view MD3s, texture, icon, firing and
reload sounds, and the then-current weapon definition. That definition uses
stock Enemy Territory animation, hand, and flash assets by reference; those
base-game assets are not copied here.

These files are kept outside `pak/` so the current NoQuarter-derived source
files remain unchanged. The package builder does not yet substitute this set
into the official PK3. Do not treat this directory alone as release clearance:
other unresolved NoQuarter-derived assets remain in the current package tree.
