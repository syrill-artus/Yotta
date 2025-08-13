#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

DTFLUXREMOTE_API DECLARE_LOG_CATEGORY_EXTERN(logDTFluxRemote, Log, All);

class DTFLUXREMOTE_API FDTFluxRemoteModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
