#include <gengine.h>
#include <raylib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define CUSTOM_STREAM_MAGIC 0x47454E47u // "GENG"

static GEnginePublicContext* ctx = NULL;
static GEngineScene* savedScene = NULL;

// ============================================================================
// CUSTOM LOGIC SUBSYSTEM (con stato interno da serializzare)
// ============================================================================

typedef struct {
    uint32_t tickCount;
    float    accumulatedTime;
    float    direction;       // +1.0f destra, -1.0f sinistra
    int32_t  bounceCount;
    bool     boostActive;
} CustomLogicState;

static CustomLogicState logicState = {
    .tickCount = 0,
    .accumulatedTime = 0.0f,
    .direction = 1.0f,
    .bounceCount = 0,
    .boostActive = false
};

static void CustomLogic_FrameStart(void) {
    float dt = GetFrameTime();
    logicState.tickCount++;
    logicState.accumulatedTime += dt;

    // Input di test per Save / Load / Wipe scena
    if (IsKeyPressed(KEY_S)) {
        if (savedScene) {
            GEngineFreeScene(&savedScene);
        }
        savedScene = GEngineSaveScene("Checkpoint_01");
        if (savedScene) {
            printf("[SAVE] Scena '%s' salvata | Tick: %u | Time: %.2fs | Bounces: %d | Dir: %.1f\n",
                   GEngineGetSceneName(savedScene),
                   logicState.tickCount,
                   logicState.accumulatedTime,
                   logicState.bounceCount,
                   logicState.direction);
        }
    }

    if (IsKeyPressed(KEY_L)) {
        if (savedScene && GEngineIsSceneValid(savedScene)) {
            printf("[LOAD] Caricamento scena '%s'...\n", GEngineGetSceneName(savedScene));
            GEngineLoadScene(savedScene);
            printf("[LOAD] Ripristinato     | Tick: %u | Time: %.2fs | Bounces: %d | Dir: %.1f\n",
                   logicState.tickCount,
                   logicState.accumulatedTime,
                   logicState.bounceCount,
                   logicState.direction);
        } else {
            printf("[LOAD] Nessuna scena valida in memoria (premi S prima).\n");
        }
    }

    if (IsKeyPressed(KEY_N)) {
        printf("[NEW] Svuoto la scena corrente (GEngineMakeNewScene).\n");
        GEngineMakeNewScene();
        logicState = (CustomLogicState){ .direction = 1.0f };
    }
}

static void CustomLogic_Callback(GameObjectID id, void** components) {
    (void)id;
    Transform2DComponent* transform = (Transform2DComponent*)components[0];

    float speed = logicState.boostActive ? 420.0f : 220.0f;
    transform->position.x += logicState.direction * speed * GetFrameTime();

    // Rimbalzo ai bordi dello schermo
    if (transform->position.x > 740.0f) {
        transform->position.x = 740.0f;
        logicState.direction = -1.0f;
        logicState.bounceCount++;
        logicState.boostActive = !logicState.boostActive;
    } else if (transform->position.x < 60.0f) {
        transform->position.x = 60.0f;
        logicState.direction = 1.0f;
        logicState.bounceCount++;
        logicState.boostActive = !logicState.boostActive;
    }
}

static void CustomLogic_Serialize(GEngineBinaryStream stream) {
    uint32_t magic = CUSTOM_STREAM_MAGIC;

    // Scriviamo tipi di taglie diverse (4, 4, 4, 4, 1 byte) per stressare l'offset dello stream
    stream.write(stream.ctx, &magic, sizeof(magic));
    stream.write(stream.ctx, &logicState.tickCount, sizeof(logicState.tickCount));
    stream.write(stream.ctx, &logicState.accumulatedTime, sizeof(logicState.accumulatedTime));
    stream.write(stream.ctx, &logicState.direction, sizeof(logicState.direction));
    stream.write(stream.ctx, &logicState.bounceCount, sizeof(logicState.bounceCount));
    stream.write(stream.ctx, &logicState.boostActive, sizeof(logicState.boostActive));
}

static void CustomLogic_Deserialize(GEngineBinaryStream stream) {
    uint32_t magic = 0;
    stream.read(stream.ctx, &magic, sizeof(magic));

    if (magic != CUSTOM_STREAM_MAGIC) {
        printf("[ERROR] CustomLogic_Deserialize: magic non valido (letto 0x%X)! Controlla cursor!\n",
               magic);
    }

    stream.read(stream.ctx, &logicState.tickCount, sizeof(logicState.tickCount));
    stream.read(stream.ctx, &logicState.accumulatedTime, sizeof(logicState.accumulatedTime));
    stream.read(stream.ctx, &logicState.direction, sizeof(logicState.direction));
    stream.read(stream.ctx, &logicState.bounceCount, sizeof(logicState.bounceCount));
    stream.read(stream.ctx, &logicState.boostActive, sizeof(logicState.boostActive));
}

// ============================================================================
// CUSTOM RENDER SUBSYSTEM (Serialize/Deserialize = NULL per testare lo skip)
// ============================================================================

static void Render_FrameStart(void) {
    BeginMode2D(ctx->mainCamera2D);
}

static void Render_Callback(GameObjectID id, void** components) {
    (void)id;
    Transform2DComponent* transform = (Transform2DComponent*)components[0];

    Color boxColor = logicState.boostActive ? ORANGE : SKYBLUE;
    DrawRectangleV(
        (Vector2){ transform->position.x - 25.0f, transform->position.y - 25.0f },
        (Vector2){ 50.0f * transform->scale.x, 50.0f * transform->scale.y },
        boxColor
    );
}

static void Render_FrameEnd(void) {
    EndMode2D();

    DrawText("CONTROLLI: [S] SaveScene | [L] LoadScene | [N] MakeNewScene", 15, 15, 18, RAYWHITE);
    DrawText(TextFormat("Subsystem State -> Tick: %u | Time: %.2fs | Bounces: %d | Boost: %s",
                        logicState.tickCount,
                        logicState.accumulatedTime,
                        logicState.bounceCount,
                        logicState.boostActive ? "ON" : "OFF"),
             15, 45, 18, GREEN);

    if (savedScene) {
        DrawText(TextFormat("Snapshot in RAM: '%s' (Pronto per [L])", GEngineGetSceneName(savedScene)),
                 15, 75, 18, YELLOW);
    } else {
        DrawText("Snapshot in RAM: NESSUNO (Premi [S] per salvare)", 15, 75, 18, GRAY);
    }
}

// ============================================================================
// ENTRY POINT
// ============================================================================

int main(void) {
    ctx = GEngineInitialize("GEngine - Scene Save/Load Test", 800, 600);
    if (!ctx) return -1;

    ctx->backgroundColor = (Color){ 20, 20, 24, 255 };

    // 1. Subsystem Logico con serializzazione custom
    GEngineRegisterSubSystem(
        NULL, NULL,
        CustomLogic_FrameStart, CustomLogic_Callback, NULL,
        CustomLogic_Serialize, CustomLogic_Deserialize,
        GENGINE_SUBSYSTEM_TYPE_LOGIC, false,
        1, ctx->defaultComponents.transform2D
    );

    // 2. Subsystem Render senza serializzazione (Serialize/Deserialize = NULL)
    GEngineRegisterSubSystem(
        NULL, NULL,
        Render_FrameStart, Render_Callback, Render_FrameEnd,
        NULL, NULL,
        GENGINE_SUBSYSTEM_TYPE_RENDER, true,
        1, ctx->defaultComponents.transform2D
    );

    // Creazione entità di test
    GameObjectID player = GEngineCreateGameObject("PlayerBox");
    Transform2DComponent initialTransform = {
        .position = { 100.0f, 300.0f },
        .scale    = { 1.0f, 1.0f },
        .rotation = 0.0f
    };
    GEngineAttachComponent(player, ctx->defaultComponents.transform2D, &initialTransform);

    GEngineStartGame();

    while (GEngineGameWantsToRun()) {
        GEngineProcessFrame();
    }

    if (savedScene) {
        GEngineFreeScene(&savedScene);
    }

    GEngineTerminate();
    return 0;
}
