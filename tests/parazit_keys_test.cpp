// Link the production UI objects. Only the engine's bindings and hints are simulated.
#include <bgame/impl.h>
#include <cassert>
#include <cstdio>

extern "C" void dllEntry(intptr_t (QDECL *)(intptr_t, ...));
extern void UI_RunMenuScript(char **);
extern qboolean Item_Bind_HandleKey(itemDef_t *, int, qboolean);

static char bindings[256][128];
static char hint[256];

static void bindKey(int key, const char *action) {
    assert(key >= 0 && key < 256);
    Q_strncpyz(bindings[key], action, sizeof(bindings[key]));
}

static void findKeys(const char *action, int *first, int *second) {
    *first = *second = -1;
    for (int i = 0; i < 256; ++i) {
        if (Q_stricmp(bindings[i], action)) continue;
        if (*first < 0) *first = i;
        else {
            *second = i;
            break;
        }
    }
}

static intptr_t QDECL engineStub(intptr_t cmd, ...) {
    assert(cmd == UI_CVAR_SET);
    return 0;
}

static void script(const char *name) {
    char buf[128];
    Q_strncpyz(buf, name, sizeof(buf));
    char *args = buf;
    UI_RunMenuScript(&args);
}

int main() {
    dllEntry(engineStub);
    auto &dc = uiInfo.uiDC;
    dc.getKeysForBinding = findKeys;
    dc.getBindingBuf = [](int key, char *buf, int size) { Q_strncpyz(buf, bindings[key], size); };
    dc.setBinding = bindKey;
    dc.setCVar = [](const char *name, const char *value) {
        assert(!strcmp(name, "ui_parazitKeyHint"));
        Q_strncpyz(hint, value, sizeof(hint));
    };
    Init_Display(&dc);
    menuDef_t menu{};
    menu.window.name = "parazit_keys";
    itemDef_t item{};
    item.parent = &menu;
    item.cvar = "hitregions";
    item.type = ITEM_TYPE_BIND;
    auto press = [&](int key) { Menu_HandleKey(&menu, key, qtrue); };
    auto capture = [&]() {
        assert(!Display_KeyBindPending());
        assert(Item_Bind_HandleKey(&item, K_MOUSE1, qtrue));
        assert(Display_KeyBindPending());
    };

    for (auto page : {"parazit_keys", "parazit_keys_stats", "parazit_keys_camera"}) {
        menu.window.name = page;
        capture();
        press(K_ESCAPE);
        assert(!Display_KeyBindPending());
    }
    menu.window.name = "parazit_keys_stats";
    bindKey('z', "+attack");
    bindKey('w', "+forward");
    script("parazitKeysOpen");
    capture();
    press('z');
    assert(strstr(hint, "Key in use") && !strcmp(bindings['z'], "+attack"));
    press(K_ESCAPE);
    assert(!strcmp(bindings['z'], "+attack"));
    capture();
    press('z');
    assert(!strcmp(bindings['z'], "+attack"));
    press('z');
    assert(!strcmp(bindings['z'], "hitregions"));
    capture();
    press('x');
    assert(!strcmp(bindings['x'], "hitregions"));
    capture();
    press(K_DEL);
    assert(!bindings['z'][0] && !bindings['x'][0]);

    // Expired confirmation must prompt again. Reopening reads engine state.
    bindKey('v', "hitregions");
    script("parazitKeysOpen");
    assert(!strcmp(bindings['v'], "hitregions"));
    script("parazitKeysReset");
    assert(!bindings[K_HOME][0]);
    dc.realTime = 4100;
    script("parazitKeysReset");
    assert(!bindings[K_HOME][0]);
    script("parazitKeysReset");
    assert(!bindings['v'][0] && !strcmp(bindings['w'], "+forward"));
    assert(!strcmp(bindings[K_HOME], "hitregions") && !strcmp(bindings[K_END], "smgranks"));
    assert(!strcmp(bindings[K_F5], "scorePage") && !strcmp(bindings[K_F7], "records"));
    assert(!strcmp(bindings[K_INS], "myreports") && !strcmp(bindings[K_PGUP], "parazitinfo"));
    for (const auto &action : bindings)
        if (*action && strcmp(action, "+forward")) puts(action);
}
