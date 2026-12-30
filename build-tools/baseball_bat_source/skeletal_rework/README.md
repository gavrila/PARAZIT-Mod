# PARAZIT-Mod 4.2.0 — Baseball Bat Skeletal Rework
Pachet de dezvoltare, nu release gata testat. Combină modelul și materialele PARAZIT originale din Rework, viewmodelurile refăcute în Blender, și **clipuri MDX noi pentru third-person**, calibrate pe pak0.pk3 furnizat. Nu include mesh-uri, texturi sau fișiere originale din pak0. Nu modifica pak0.
 
## Conținut
- bat.md3 world, iconiță, lemn/inscripție PARAZIT, tricolor și mâner din Rework; păstrate intenționat.
- bat_view_allies.md3 / bat_view_axis.md3: 39 cadre, 60 FPS; poziție first-person mai joasă, manșete suprapuse, două mâini, armature + IK. Sursa Blender editabilă.
- animations/parazit/bat_stance.mdx: 282 cadre, 53 oase, 6 clipuri noi cu prindere calculată pe scheletul real. Folosește numai partea de sus a corpului împreună cu animația normală a picioarelor. Nu este o rotație de Panzer/MP40.
- bat_stance.aninc: tabel clipuri; bat_stance_integration.json: decalaj și axele transformării relative față de tag_weapon, măsurate local.
- preview: randări offline; nu capturi din client.
- source: generator regenerabil pe pak0 local + surse Blender/validator.
 
## Verificări locale
Structură MD3, limite și indexare, frame bounds, integritatea prinderii, lungimi de os și roundtrip de compresie MDX: PASS offline. Toate cele 10 modele de clase temperate au același tag_weapon în arhiva furnizată. Matricea MDX a fost verificată prin randarea diagnostică a mesh-ului local. Limba și versiunea motorului nu schimbă cerința de test în client. Clipurile torso folosesc o bază neutră pentru restul scheletului, nu sunt animații complete de locomocție. Contactul atacului este la cadrul 14 (≈233 ms; interval 233–250 ms, sincronizează cu 240 ms din implementarea curentă). Eliberarea aruncării este propusă la cadrul 16 (≈267 ms), validare în joc obligatorie. Nu există dovadă că animațiile sunt deja integrate în codul local. 
 
## Integrare OpenCode
Vezi OPENCODE.txt. Folosește pak/ drept rădăcină virtuală PK3; source/ și preview/ sunt pentru dezvoltare. Nu pune JSON în distribuția media dacă nu este necesar. Verifică și înlătură numai fișierele vechi care suprascriu aceste căi; nu șterge restul modului. Un nou fișier MDX nu este selectat automat de joc: înregistrare în animgroup și dispatch real pe arma separată sunt obligatorii.
