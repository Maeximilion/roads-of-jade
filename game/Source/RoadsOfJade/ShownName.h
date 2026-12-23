#pragma once

#include "CharacterRules.h"
#include "Containers/UnrealString.h"
#include "Misc/Optional.h"

namespace RoadsOfJade
{
// What the server knows about a character's names. Job is set while the job suit is worn.
struct FCharacterIdentity
{
    FString Name;
    FString Guild;
    ECharacterJob Job = ECharacterJob::None;
    FString Alias;
    int32 JobLevel = 0;
};

// What one viewer is told.
struct FShownName
{
    FString Name;
    FString Guild;
    ECharacterJob Job = ECharacterJob::None;
    TOptional<int32> JobLevel;
};

// Server side, as in the reference: a character in a job suit goes by its alias, and the guild is not shown. Its job
// level is for its owner alone, and nobody else ever learns the name behind the alias.
inline FShownName GetShownName(const FCharacterIdentity& Who, const bool bToOwner)
{
    if (Who.Job == ECharacterJob::None)
    {
        return { Who.Name, Who.Guild };
    }
    return { Who.Alias, FString(), Who.Job, bToOwner ? TOptional<int32>(Who.JobLevel) : TOptional<int32>() };
}
}
