# Story Scene / Story Movie phases — UNVERIFIED DRAFT C

> **UNVERIFIED.** Hand-decoded from the raw bytes of SLUS_207.66 (0x101A48–0x101F14, 21 functions).
> Nothing here has been compiled or matched. Use it as a starting point for matching work.
> Every function's instruction count was checked against its `size:` in `config/us/symbol_addrs.txt`.
> These functions probably live in the same source file as IngameScene (they share `ingame_scene` at 0x26B510).

## What this file does (plain words)
The game runs as a list of "phases" (normal play, menu, door opening, and so on).
Each phase has small functions: `init_` (start), `end_` (finish), `pre_`/`after_`, and `one_` (run once per frame).
This file holds the phases for:
- **Story Scene**: a cut-scene made with the game's own models in the rooms.
  - *PreLoad*: get memory, load the scene data and the rooms.
  - *Main*: play the scene, then pick the next phase.
- **Story Movie**: a pre-made video.
  - *PreLoad*: load the movie's effect data.
  - *Main*: play the video, then pick the next phase.

## Data

```cpp
// ingame_scene @ 0x26B510 (size 0x10) — see IngameScene_draft.md
typedef struct {
    int    scene_no;   // 0x00
    u_int *scene_buf;  // 0x04  2 MB buffer from mem_utilGetMem (set in init_Story_Scene)
    int    pl_step;    // 0x08  PreLoad step: 1 = start, 2 = loading data, 3 = loading rooms
    int    step;       // 0x0C  room-load step used by IngameSceneLoadRoom
} INGAME_SCENE_CTRL;

extern INGAME_SCENE_CTRL ingame_scene;   // 0x26B510
u_int *pSceneMovieEffect;                // 0x3409D8 (gp-relative, gp-0x6D18)
extern PLAYER_WRK plyr_wrk;              // 0x2E0D00 (only +0x10 and +0xFA used here)
```
Field names at 0x04 and 0x08 are invented. Their use is read from the code below.
GPHASE values seen here: 0x40, 0x41, 0x42, 0x43. Their names are unknown.
Guess: 0x40 = Story_Scene_PreLoad, 0x41 = Story_Scene_Main, 0x42 = Story_Movie_PreLoad, 0x43 = Story_Movie_Main.

## Functions

```cpp
// ---------- Story Scene ----------

// 0x101A48  size 0x3C (+nop)
void init_Story_Scene(void)
{
    ingame_scene.scene_buf = (u_int *)mem_utilGetMem(0x200000);   // 2 MB
    StreamAutoSetExclusiveMode(1, 3);
}

// 0x101A88  size 0x48
void end_Story_Scene(void)
{
    if (ingame_scene.scene_buf != NULL) {
        mem_utilFreeMem(ingame_scene.scene_buf);
        ingame_scene.scene_buf = NULL;
    }
    StreamAutoSetExclusiveMode(0, 3);
}

// 0x101AD0  size 0x8
int pre_Story_Scene(GPHASE_ENUM phase)   { return 0; }
// 0x101AD8  size 0x8
int after_Story_Scene(GPHASE_ENUM phase) { return 0; }

// 0x101AE0  size 0x18
void init_Story_Scene_PreLoad(void)
{
    ingame_scene.pl_step = 1;
    ingame_scene.step = 0;
}

// 0x101AF8  size 0x8
void end_Story_Scene_PreLoad(void) { }

// 0x101B00  size 0xF8
int one_Story_Scene_PreLoad(GPHASE_ENUM phase)
{
    INGAME_SCENE_CTRL *isc = &ingame_scene;

    IngameCameraMain();
    IngameDrawSub();

    switch (isc->pl_step) {
    case 1:
        InitSceneWork();
        isc->pl_step = 2;
        /* fall through */
    case 2:
        if (SceneAllLoad(isc->scene_no, isc->scene_buf) == 0) break;   // still loading
        if (IngameSceneRoomLoadCheck(SceneRoomNoGet()) == 0
         || IngameSceneRoomLoadCheck(SceneSubRoomNoGet()) == 0) {
            isc->pl_step = 3;              // rooms must be loaded first
        } else {
            SetNextGPhase(0x41);           // everything ready
        }
        break;
    case 3:
        if (IngameSceneLoadRoom(isc) == 0) {
            SetNextGPhase(0x41);
        }
        break;
    }
    return 0;
}
// Asm: compiled as if/else on pl_step (no jump table): ==2, <3 && ==1, ==3.

// 0x101BF8  size 0x34 (+nop)
void init_Story_Scene_Main(void)
{
    IngameSceneDrawRoomInit();
    SceneInitializeIngame();
    SetDebugMenuSwitch(0);
    IngameLoopSEPause();
}

// 0x101C30  size 0x68
void end_Story_Scene_Main(void)
{
    SceneEndProc();
    SetDebugMenuSwitch(1);
    IngameLoopSERestart();

    if (MhCtlGetRoomNo(*(short *)((char *)&plyr_wrk + 0xFA),
                       (float *)((char *)&plyr_wrk + 0x10)) != -2) {
        MapLoadSetDrawFlg2(MapLoadGetBuffID(GetPlyrAreaNo()) ^ 1, 2);
    }
}
// plyr_wrk+0xFA is loaded with lh (a short); +0x10 is probably the player position.

// 0x101C98  size 0x80
int one_Story_Scene_Main(GPHASE_ENUM phase)
{
    SceneDraw(ingame_scene.scene_no);

    if (SceneIsEnd()) {
        int no = ingame_scene.scene_no;
        if (no == 15 || no == 0x36 || no == 9) {
            SetPlyrFinderQEnd();           // these scenes end with the camera put away
        }
        IngameSceneReq(-1);
        SetNextGPhase(IngameDecideNextPhase());
    }
    return 0;
}

// ---------- Story Movie ----------

// 0x101D18  size 0x20
void init_Story_Movie(void)  { StreamAutoSetPlayNum(0, 3); }

// 0x101D38  size 0x20
void end_Story_Movie(void)   { StreamAutoSetPlayNum(2, 100); }

// 0x101D58  size 0x8
int pre_Story_Movie(GPHASE_ENUM phase)   { return 0; }
// 0x101D60  size 0x8
int after_Story_Movie(GPHASE_ENUM phase) { return 0; }

// 0x101D68  size 0x70
void init_Story_Movie_PreLoad(void)
{
    int file_no = SceneEffectDataFileNoGet(ingame_scene.scene_no);

    pSceneMovieEffect = (u_int *)SAFE_MALLOC(GetSystemHeapWrkP(), 0, GetFileSize(file_no));
    if (pSceneMovieEffect != NULL) {
        LoadReq(file_no, (u_int)pSceneMovieEffect);
    }
}
// Asm: the store to pSceneMovieEffect sits in the delay slot of the beq.

// 0x101DD8  size 0x8
void end_Story_Movie_PreLoad(void) { }

// 0x101DE0  size 0x50
int one_Story_Movie_PreLoad(GPHASE_ENUM phase)
{
    IngameCameraMain();
    IngameDrawSub();

    if (StreamAutoIsAllStop() && IsLoadEndAll()) {
        SetNextGPhase(0x43);
    }
    return 0;
}

// 0x101E30  size 0x34 (+nop)
void init_Story_Movie_Main(void)
{
    InitMovieWithTitle(ingame_scene.scene_no, 1);
    SetDebugMenuSwitch(0);
    IngameLoopSEPause();
}

// 0x101E68  size 0x54 (+nop)
void end_Story_Movie_Main(void)
{
    EndMovieWithTitle();
    SetDebugMenuSwitch(1);
    IngameLoopSERestart();

    if (pSceneMovieEffect != NULL) {
        heapCtrlFree(GetSystemHeapWrkP(), pSceneMovieEffect);
    }
    pSceneMovieEffect = NULL;
    SceneEffectEnd();
}
// Asm: "sw zero, pSceneMovieEffect" is in the delay slot of jal SceneEffectEnd,
// so in the source the NULL store may come just before or just after the call.

// 0x101EC0  size 0x54 (+nop)
int one_Story_Movie_Main(GPHASE_ENUM phase)
{
    if (PlayMovieWithTitle()) {            // non-zero = movie finished (guess)
        IngameSceneReq(-1);
        SetNextGPhase(IngameDecideNextPhase());
    }
    SceneMovieEffectMain(MovieCountGet(), pSceneMovieEffect);
    return 0;
}
```

## Functions called (names from symbol_addrs.txt)
| Address | Name |
|---|---|
| 0x1B3280 | mem_utilGetMem__Fi |
| 0x1B32A8 | mem_utilFreeMem__FPv |
| 0x225B38 | StreamAutoSetExclusiveMode |
| 0x2258F8 | StreamAutoSetPlayNum |
| 0x226650 | StreamAutoIsAllStop |
| 0x19C378 | IngameCameraMain__Fv |
| 0x19C3A0 | IngameDrawSub__Fv |
| 0x19BB88 | IngameSceneReq__Fi |
| 0x19BE18 | IngameDecideNextPhase__Fv |
| 0x19CDE0 | IngameLoopSEPause__Fv |
| 0x19CE18 | IngameLoopSERestart__Fv |
| 0x188850 | SetNextGPhase__F14GPHASE_ID_ENUM |
| 0x20B3D0 | InitSceneWork__Fv |
| 0x208BF8 | SceneAllLoad__FiPUi |
| 0x2096B8 | SceneInitializeIngame__Fv |
| 0x20A1B8 | SceneDraw__Fi |
| 0x20A4A0 | SceneIsEnd__Fv |
| 0x20A540 | SceneEndProc__Fv |
| 0x20B450 | SceneRoomNoGet__Fv |
| 0x20B480 | SceneSubRoomNoGet__Fv |
| 0x20BC20 | SceneEffectDataFileNoGet__Fi |
| 0x20BE08 | SceneEffectEnd__Fv |
| 0x20E628 | SceneMovieEffectMain__FiPUi |
| 0x12D138 | SetDebugMenuSwitch__Fi |
| 0x10F918 | MhCtlGetRoomNo__FiPf |
| 0x1FDA48 | GetPlyrAreaNo__Fv |
| 0x1F9EB8 | SetPlyrFinderQEnd__Fv |
| 0x1089C0 | MapLoadGetBuffID__Fi |
| 0x108548 | MapLoadSetDrawFlg2__Fii |
| 0x101830 | IngameSceneRoomLoadCheck__Fi |
| 0x101898 | IngameSceneLoadRoom__FP17INGAME_SCENE_CTRL |
| 0x1019C8 | IngameSceneDrawRoomInit__Fv |
| 0x21B170 | GetSystemHeapWrkP |
| 0x198788 | SAFE_MALLOC |
| 0x1986B0 | heapCtrlFree |
| 0x227B68 | GetFileSize |
| 0x12AE48 | LoadReq__FiUi |
| 0x12AF38 | IsLoadEndAll__Fv |
| 0x1E5930 | InitMovieWithTitle__Fii |
| 0x1E5980 | PlayMovieWithTitle__Fv |
| 0x1E59B8 | EndMovieWithTitle__Fv |
| 0x1E59E0 | MovieCountGet__Fv |

## Open questions for matching
- The real names of GPHASE values 0x40–0x43.
- Return types of the `pre_`/`after_`/`one_` functions (they all return 0 here; could be `int`).
- What the scenes 9, 15 and 0x36 have in common (they call SetPlyrFinderQEnd at the end).
- Exact PLAYER_WRK layout (only +0x10 and +0xFA are used here).
- `one_Story_Scene_PreLoad`'s switch may really be an if/else chain; the asm compares 2 first, then 1, then 3.
