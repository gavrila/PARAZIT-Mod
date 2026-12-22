---
orphan: true
---

# Activarea opțiunilor din PARAZIT-Mod 3.2.5

Instalează modulele și PK3-ul din același pachet. Păstrează configurația privată și baza de date. Mută versiunile vechi și pachetul local zz_parazit_bomb_hd.pk3 în afara directorului activ. Grafica nouă pentru Bomb și saci, separarea spectatorilor și corecțiile de afișare se aplică automat.

## Server

Actualizează liniile corespunzătoare din parazit.cfg. Last Stand modifică jocul și lasă jucătorul eligibil cu 1 HP o dată pe viață. Penalizarea de mișcare durează până la patru secunde. MultiView automat poate reocupa ferestrele închise manual.

```text
// PARAZIT-Mod 3.2.5 - fragment pentru parazit.cfg, nu inlocui tot fisierul.
// Daca ai o cale personalizata pentru ForceCvar, pastreaz-o.
set przac_forceCvarFile "przac/przac_forcecvar.cfg"
set g_parazitSandbags "1"
set g_parazitTacticalPing "1"
set g_parazitMultiView "1"
set g_parazitMultiViewAuto "1"
set g_parazitDynamicDeaths "1"
set g_parazitLastStand "1"
set g_parazitLastStandDuration "4000"
// Bomb: Engineer nivel 5, bit 512 in g_weapons.
// Valoarea standard 13754367 include deja acest bit.
// Pentru o valoare personalizata adauga 512 numai daca bitul lipseste.
```

## Reguli pentru clienți

Actualizează regulile din fișierul indicat de przac_forceCvarFile. Primele trei sunt noi față de politica standard din 3.2.3 Beta 2. Ultimele patru sunt deja active în configurația livrată. Pictograma PRZAC apare doar la clienții cu stare confirmată.

```text
// Fragment pentru przac/przac_forcecvar.cfg. Actualizeaza regulile existente.
forcecvar cg_parazitHelmetPhysics 1
forcecvar cg_parazitTracerHD 1
forcecvar cg_parazitTacticalPing 1
forcecvar cg_parazitSuppression 1
forcecvar cg_parazitScoreboardIntegrity 1
forcecvar cg_parazitScoreboardRoles 1
forcecvar cg_parazitScoreboardRank 1
```

După instalare, pornește serverul cu configurația actualizată. Pentru modificări ulterioare ale regulilor folosește comanda de administrator `!przac_reload`. Nu executa fișierul de reguli cu exec. Verifică mesajul de încărcare în consola serverului.

## Comenzi în joc

- `/sandbags` pentru un Engineer în viață pe teren drept și liber.
- `/tacticalping` pentru marcarea unei suprafețe vizibile pentru echipă.
- `/inspect` pentru inspectarea unei arme compatibile.
- `/scorePage` pentru următoarea pagină de scor.

Bomb se acordă la echiparea unui Engineer de nivel 5 în Explosives and Construction dacă bitul 512 este activ. Opțiunea cg_parazitDynamiteVariant afectează doar dinamita nearmată. Exemplul systemd pentru recuperare după opriri neașteptate se configurează separat de CVAR-uri.

## Comenzi și camere în 3.2.5

În PARAZIT Options > Key Bindings poți modifica cele 36 de comenzi, durata timerului și ID-ul urmărit. Jocul salvează automat modificările. Apasă din nou o tastă ocupată pentru a confirma înlocuirea sau ESC pentru anulare. Delete șterge asocierea. Profilul opțional se încarcă local cu `/exec parazit-bind.cfg` după ce salvezi tastele cu `/writeconfig backup_parazit-bind.cfg`.

În MultiView automat, SPACE schimbă camerele. Rotația se repetă la 10 secunde. Jucătorii eligibili au prioritate, iar boții ocupă locurile libere. Flacăra fitilului și gradele din profil se afișează automat.
