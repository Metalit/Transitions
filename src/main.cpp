#include "main.hpp"

#include "settings.hpp"
#include "beatsaber-hook/hooking.hpp"
#include "bsml/BSML.hpp"

#include "GlobalNamespace/GameScenesManager.hpp"
#include "GlobalNamespace/HealthWarningViewController.hpp"

static modloader::ModInfo modInfo = {MOD_ID, VERSION, 0};

using namespace GlobalNamespace;

MAKE_HOOK_MATCH(
    HealthWarningViewController_DidActivate,
    &HealthWarningViewController::DidActivate,
    void,
    HealthWarningViewController* self,
    bool firstActivation,
    bool addedToHierarchy,
    bool screenSystemEnabling
) {
    if (getConfig().ShowWarning.GetValue() || !addedToHierarchy) {
        return HealthWarningViewController_DidActivate(self, firstActivation, addedToHierarchy, screenSystemEnabling);
    }

    // The scene needs a view to present. Let the game start its own auto-dismiss coroutine.
    const bool requiresInteraction = self->_requiresInteraction;
    const float duration = self->_duration;
    self->Init(false);
    self->_duration = 0.0f;
    HealthWarningViewController_DidActivate(self, firstActivation, addedToHierarchy, screenSystemEnabling);
    self->_duration = duration;
    self->Init(requiresInteraction);
}

MAKE_HOOK_MATCH(
    GameScenesManager_PushScenes,
    &GameScenesManager::PushScenes,
    void,
    GameScenesManager* self,
    ScenesTransitionSetupData* scenesTransitionSetupData,
    float minDuration,
    System::Action* afterMinDurationCallback,
    System::Action_1<Zenject::DiContainer*>* finishCallback
) {
    if (getConfig().OverrideLength.GetValue())
        minDuration = getConfig().TransitionLength.GetValue();

    GameScenesManager_PushScenes(self, scenesTransitionSetupData, minDuration, afterMinDurationCallback, finishCallback);
}

MAKE_HOOK_MATCH(
    GameScenesManager_PopScenes,
    &GameScenesManager::PopScenes,
    void,
    GameScenesManager* self,
    float minDuration,
    System::Action* afterMinDurationCallback,
    System::Action_1<Zenject::DiContainer*>* finishCallback
) {
    if (getConfig().OverrideLength.GetValue())
        minDuration = getConfig().TransitionLength.GetValue();

    GameScenesManager_PopScenes(self, minDuration, afterMinDurationCallback, finishCallback);
}

MAKE_HOOK_MATCH(
    GameScenesManager_ReplaceScenes,
    &GameScenesManager::ReplaceScenes,
    void,
    GameScenesManager* self,
    ScenesTransitionSetupData* scenesTransitionSetupData,
    bool shouldReclaimMemory,
    ArrayW<System::Collections::IEnumerator*> beforeNewScenesActivateRoutines,
    float minDuration,
    System::Action* afterMinDurationCallback,
    System::Action_1<Zenject::DiContainer*>* finishCallback
) {
    if (getConfig().OverrideLength.GetValue())
        minDuration = getConfig().TransitionLength.GetValue();

    GameScenesManager_ReplaceScenes(
        self, scenesTransitionSetupData, shouldReclaimMemory, beforeNewScenesActivateRoutines, minDuration, afterMinDurationCallback, finishCallback
    );
}

extern "C" __attribute__((visibility("default"))) void setup(CModInfo* info) {
    *info = modInfo.to_c();
    getConfig().Init(modInfo);

    logger.info("Completed setup!");
}

extern "C" __attribute__((visibility("default"))) void late_load() {
    BSML::Register::RegisterSettingsMenu("Transitions", SettingsDidActivate, true);

    logger.info("Installing hooks...");
    INSTALL_HOOK(logger, HealthWarningViewController_DidActivate);
    INSTALL_HOOK(logger, GameScenesManager_PushScenes);
    INSTALL_HOOK(logger, GameScenesManager_PopScenes);
    INSTALL_HOOK(logger, GameScenesManager_ReplaceScenes);
    logger.info("Installed all hooks!");
}
