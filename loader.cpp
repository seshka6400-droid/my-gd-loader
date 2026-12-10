#include <jni.h>
#include <dlfcn.h>
#include <dirent.h>
#include <string>
#include <android/log.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MyLoader", __VA_ARGS__)

void loadMods() {
    std::string modsDir = "/storage/emulated/0/MyGDLoader/mods/";
    DIR* dir = opendir(modsDir.c_str());
    if (!dir) {
        LOGI("Папка с модами не найдена");
        return;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename = entry->d_name;
        if (filename.size() > 3 && filename.substr(filename.size() - 3) == ".so") {
            std::string fullPath = modsDir + filename;
            void* handle = dlopen(fullPath.c_str(), RTLD_NOW);
            if (handle) {
                LOGI("Мод загружен: %s", filename.c_str());
            } else {
                LOGI("Ошибка загрузки %s: %s", filename.c_str(), dlerror());
            }
        }
    }
    closedir(dir);
}

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved) {
    LOGI("Мой загрузчик успешно запущен!");
    loadMods();
    return JNI_VERSION_1_6;
}
