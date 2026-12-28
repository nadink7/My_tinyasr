#include <jni.h>
#include <string>
#include "tinyasr.h"

extern "C" {

JNIEXPORT jlong JNICALL
Java_com_example_tinyasr_TinyAsrEngine_nativeLoad(
        JNIEnv *env, jobject, jbyteArray asrBytes, jbyteArray vadBytes) {
    jsize asrLen = env->GetArrayLength(asrBytes);
    jsize vadLen = env->GetArrayLength(vadBytes);
    jbyte *asrPtr = env->GetByteArrayElements(asrBytes, nullptr);
    jbyte *vadPtr = env->GetByteArrayElements(vadBytes, nullptr);

    char err[256] = {0};
    tinyasr_models *models = tinyasr_load(
            reinterpret_cast<const uint8_t *>(asrPtr), asrLen,
            reinterpret_cast<const uint8_t *>(vadPtr), vadLen,
            err, sizeof(err));

    env->ReleaseByteArrayElements(asrBytes, asrPtr, JNI_ABORT);
    env->ReleaseByteArrayElements(vadBytes, vadPtr, JNI_ABORT);

    if (models != nullptr) {
        tinyasr_set_threads(models, 2);
    }
    return reinterpret_cast<jlong>(models);
}

JNIEXPORT jlong JNICALL
Java_com_example_tinyasr_TinyAsrEngine_nativeSessionNew(
        JNIEnv *env, jobject, jlong modelsPtr, jstring langs) {
    auto *models = reinterpret_cast<tinyasr_models *>(modelsPtr);
    const char *cLangs = env->GetStringUTFChars(langs, nullptr);
    tinyasr_session *session = tinyasr_session_new(models, cLangs, nullptr, nullptr, 0, 0);
    env->ReleaseStringUTFChars(langs, cLangs);
    return reinterpret_cast<jlong>(session);
}

JNIEXPORT jstring JNICALL
Java_com_example_tinyasr_TinyAsrEngine_nativeSessionPush(
        JNIEnv *env, jobject, jlong sessionPtr, jfloatArray pcmArray) {
    auto *session = reinterpret_cast<tinyasr_session *>(sessionPtr);
    jsize len = env->GetArrayLength(pcmArray);
    jfloat *pcm = env->GetFloatArrayElements(pcmArray, nullptr);

    const char *json = tinyasr_session_push(session, pcm, len);
    env->ReleaseFloatArrayElements(pcmArray, pcm, JNI_ABORT);

    return env->NewStringUTF(json ? json : "[]");
}

JNIEXPORT jstring JNICALL
Java_com_example_tinyasr_TinyAsrEngine_nativeSessionFinish(
        JNIEnv *env, jobject, jlong sessionPtr) {
    auto *session = reinterpret_cast<tinyasr_session *>(sessionPtr);
    const char *json = tinyasr_session_finish(session);
    return env->NewStringUTF(json ? json : "[]");
}

JNIEXPORT void JNICALL
Java_com_example_tinyasr_TinyAsrEngine_nativeSessionFree(
        JNIEnv *, jobject, jlong sessionPtr) {
    tinyasr_session_free(reinterpret_cast<tinyasr_session *>(sessionPtr));
}

JNIEXPORT void JNICALL
Java_com_example_tinyasr_TinyAsrEngine_nativeFree(
        JNIEnv *, jobject, jlong modelsPtr) {
    tinyasr_free(reinterpret_cast<tinyasr_models *>(modelsPtr));
}

}
