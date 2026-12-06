# IngameScene — UNVERIFIED DRAFT C

> **UNVERIFIED.** Hand-decoded from the raw bytes of SLUS_207.66 (0x1017E0–0x101A44).
> Nothing here has been compiled or matched. Use it as a starting point for matching work.
> Every function's instruction count was checked against its `size:` in `config/us/symbol_addrs.txt`.
> The jump table at 0x330500 was read and matches the 5 cases below.

## What this file does (plain words)
An "in-game scene" is a story cut-scene that plays inside the normal rooms.
Before it can play, the rooms it uses must be in memory.
This file:
1. Starts a scene and decides if it is a movie or a normal scene.
2. Loads the scene's main room and its second room, one step per frame.
3. Turns on drawing for those rooms.

## Data

```cpp
// ingame_scene @ 0x26B510, size 0x10
typedef struct {
    int scene_no;   // 0x00  set by IngameSceneInit
    int pad04;      // 0x04  unknown
    int pad08;      // 0x08  unknown
    int step;       // 0x0C  load step, 0..4 (used by IngameSceneLoadRoom)
} INGAME_SCENE_CTRL;

INGAME_SCENE_CTRL ingame_scene;
```
Only offsets 0x00 and 0x0C are used in this file. The other fields are unknown.

## Functions

```cpp
// 0x1017E0  size 0x4C (+1 nop padding)
// Returns the next game phase: 0x42 for a movie scene, 0x40 otherwise (guess at meaning).
int IngameSceneInit(int scene_no)
{
    ingame_scene.scene_no = scene_no;
    EvChapterDispEndRelease();
    EvDisp2DEndReq(0);
    return SceneDecisionMovie(scene_no) ? 0x42 : 0x40;
}
// Asm detail: the result uses movn (pick 0x42 if non-zero, else 0x40).
// The store to ingame_scene is in the delay slot of the first jal.

// 0x101830  size 0x64
// Returns 1 if the room is already loaded in BOTH map buffers (or room < 0).
int IngameSceneRoomLoadCheck(int room_no)
{
    int i;

    if (room_no >= 0) {
        for (i = 0; i < 2; i++) {
            if (room_no != MapLoadGetRoomNo4BuffID(i)) {
                return 0;
            }
        }
    }
    return 1;
}
// Hmm: "both buffers" looks odd. Maybe the real code is different (e.g. a flag variable).
// The asm keeps the result in s2 (starts at 1, set to 0 on a mismatch).

// 0x101898  size 0x130
// Called every frame. Returns 1 while still loading, 0 when done.
int IngameSceneLoadRoom(INGAME_SCENE_CTRL *ctrl)
{
    int busy = 1;

    switch (ctrl->step) {
    case 0:                                       // wait for any old load to finish
        if (MapLoadCheckLoadNow()) break;
        ctrl->step = 1;
        /* fall through */
    case 1:                                       // start loading the sub room
        if (IngameSceneRoomLoadCheck(SceneSubRoomNoGet())) {
            ctrl->step = 3;
        } else {
            MapLoadMoveRoom(SceneSubRoomNoGet());
            ctrl->step = 2;
        }
        break;
    case 2:                                       // wait for the sub room
        if (MapLoadCheckLoadNow()) break;
        ctrl->step = 3;
        /* fall through */
    case 3:                                       // start loading the main room
        if (IngameSceneRoomLoadCheck(SceneRoomNoGet())) {
            busy = 0;
        } else {
            MapLoadMoveRoom(SceneRoomNoGet());
            ctrl->step = 4;
        }
        break;
    case 4:                                       // wait for the main room
        busy = (MapLoadCheckLoadNow() != 0);
        break;
    }

    MapLoadMain();

    if (busy == 0) {
        if (SceneSubRoomNoGet() != -1) {
            MapDoorAllPreRender(SceneRoomNoGet());
        }
    }
    return busy;
}
// Asm details:
// - sltiu step,5 + jump table at 0x330500 {0x1018D8,0x1018EC,0x101928,0x10193C,0x101970}.
// - Case 1 uses bnel with "li v0,3" in the delay slot; case 3 uses bnel with "move s1,zero".
// - Case 4 is "sltu s1,zero,v0".

// 0x1019C8  size 0x7C
// Turns on drawing for the scene's rooms.
void IngameSceneDrawRoomInit(void)
{
    MapObjRegSetSceneLoad(1);
    MapLoadSetNowRoom(SceneRoomNoGet());
    if (SceneRoomNoGet() >= 0) {
        MapLoadSetDrawFlg3(SceneRoomNoGet(), 1);
    }
    if (SceneSubRoomNoGet() >= 0) {
        MapLoadSetDrawFlg3(SceneSubRoomNoGet(), 1);
    }
    MapObjRegSetSceneLoad(0);
}
```

## Functions called (names from symbol_addrs.txt)
| Address | Name |
|---|---|
| 0x163F70 | EvChapterDispEndRelease__Fv |
| 0x163BE8 | EvDisp2DEndReq__Fi |
| 0x20AF58 | SceneDecisionMovie__Fi |
| 0x20B450 | SceneRoomNoGet__Fv |
| 0x20B480 | SceneSubRoomNoGet__Fv |
| 0x107F98 | MapLoadCheckLoadNow__Fv |
| 0x108340 | MapLoadSetNowRoom__Fi |
| 0x108590 | MapLoadSetDrawFlg3__Fii |
| 0x108A00 | MapLoadGetRoomNo4BuffID__Fi |
| 0x108E58 | MapLoadMoveRoom__Fi |
| 0x1090E8 | MapLoadMain__Fv |
| 0x1048C8 | MapDoorAllPreRender__Fi |
| 0x10A540 | MapObjRegSetSceneLoad__Fi |

## Open questions for matching
- What 0x40 / 0x42 mean (probably values of a game-phase enum).
- Fields 0x04 and 0x08 of INGAME_SCENE_CTRL are not used here.
- The `switch` with fall-through is a guess at the source shape; gotos or if-chains could also give this code.
- IngameSceneRoomLoadCheck's "both buffers must match" logic is read straight from the branches, but the C shape may differ.
