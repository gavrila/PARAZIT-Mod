# PARAZIT-Mod 3.4.0 Development Reports

Data: 2026-12-24
Branch: `parazit-3.4.0-development`
Commit validat (cod + configurație + documentație): `2cd1757c0f25b735eb2943ff61a29c72cc8688ec`
Bază: `dd8e259` (3.2.6 Stable/development baseline); `main` și tag-ul `v3.2.6` nu au fost modificate.

## Rezumat

- 3.4.0 stability/performance update (2026-12-24): Windows x64/x86 builds PASS; CTest 19/19 PASS on both architectures; Python 41/42 discovered with the known Windows `crash_supervisor_test`/`systemd-analyze` environment error; local package hashes predate this update and must be refreshed before publication. See `stability-performance-audit.md`.
- Implementare nativă 3.4.0 în branch-ul de dezvoltare, fără pachete media externe și fără modificarea proiectului PARAZIT-Media.
- Build local Windows x86 și x64 reușit; 17/17 teste CTest trec (inclusiv `profile_v2`).
- Teste Python: 41 trec; `crash_supervisor_test` este blocat pe Windows deoarece necesită `systemd-analyze` (unealtă Linux).
- Pachet local verificat: `parazit-3.4.0.pk3` (361 fișiere) și `parazit-3.4.0.zip` (module x86+x64, config server, config PRZAC, 30 preseturi Antirush).
- Smoke test server dedicat ET:Legacy 2.86.2 izolat: pornire reușită, PRZAC inițializat, SQLite migrat la `user_version 2`, `PRAGMA quick_check = ok`, fără pachete externe în calea de căutare.
- Exportul CSV PRZAC este implementat și acoperit de teste unitare/DB pentru reguli CSV și interogarea de export; scrierea efectivă în fișier pe un server live nu a fost testată runtime.\n\n- Testarea grafică interactivă completă a meniurilor și capturile de ecran reale NU au fost finalizate în această sesiune; sunt marcate explicit mai jos, fără a pretinde trecere.

## Fișiere din raport

- [feature-status.md](feature-status.md) - starea fiecărei grupe de cerințe (IMPLEMENTED / VALIDATED / FAILED / BLOCKED / NOT TESTED)
- [validation/build-and-test-results.md](validation/build-and-test-results.md) - build, teste, pachete și SHA-256
- [validation/runtime-server-startup.md](validation/runtime-server-startup.md) - dovada de pornire server izolat și schema SQLite
- [validation/server-startup-excerpt.log](validation/server-startup-excerpt.log) - extras sanitizat din logul real al serverului
- [performance/performance-summary.md](performance/performance-summary.md) - comparație performanță SQLite înainte/după
- [performance/sqlite_benchmark.json](performance/sqlite_benchmark.json) - rezultatul brut al benchmark-ului
- [stability-performance-audit.md](stability-performance-audit.md) - auditul de stabilitate/performanta fata de Xmod `dev-265` ?i limitele de compatibilitate

## Blocaje și limitări

1. **GUI runtime / screenshots**: testarea vizuală completă a fiecărui meniu și submeniu, click-through, ESC/BACK, preview-uri live și capturi reale de ecran nu a putut fi verificată automat în această sesiune; nu se declară PASS.
2. **Alte platforme**: în această sesiune locală s-au construit doar Windows x86/x64. Linux x86/x64/ARM64, macOS, Android și WASM necesită workflow-urile CI sau toolchain-uri locale neinstalate aici; nu sunt marcate drept validate.
3. **Test Linux `crash_supervisor_test`**: necesită `systemd-analyze`, indisponibil pe Windows.
4. **Publicare**: nu s-a publicat nicio versiune 3.4.0; gate-ul Stable/Experimental rămâne sub controlul explicit al maintainerului.
