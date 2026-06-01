#include <jni.h>
#include "PongJNI.h"
#include "pong_engine.h"

JNIEXPORT void JNICALL Java_PongJNI_updatePhysics(JNIEnv *env, jobject thisObj, jfloatArray gameStateArray) {
    jfloat *arr = (*env)->GetFloatArrayElements(env, gameStateArray, NULL);

    GameState state;
    
    state.ball_x  = arr[0];
    state.ball_y  = arr[1];
    state.ball_dx = arr[2];
    state.ball_dy = arr[3];
    state.pad1_y  = arr[4];
    state.pad2_y  = arr[5];
    state.score1  = (int)arr[6];
    state.score2  = (int)arr[7];
    state.width   = (int)arr[8];
    state.height  = (int)arr[9];

    update_physics(&state);

    arr[0] = state.ball_x;
    arr[1] = state.ball_y;
    arr[2] = state.ball_dx;
    arr[3] = state.ball_dy;
    arr[4] = state.pad1_y;
    arr[5] = state.pad2_y;
    arr[6] = (float)state.score1;
    arr[7] = (float)state.score2;

    (*env)->ReleaseFloatArrayElements(env, gameStateArray, arr, 0);
}
