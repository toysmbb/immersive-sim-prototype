// Fill out your copyright notice in the Description page of Project Settings.


#include "DefaultGameMode.h"
#include "GenericTeamAgentInterface.h"
#include "firstdemo/UI/GameHUD.h"

ADefaultGameMode::ADefaultGameMode()
{
    HUDClass = AGameHUD::StaticClass();

    FGenericTeamId::SetAttitudeSolver(
        [](FGenericTeamId A, FGenericTeamId B)
        {
            if (A == B)
                return ETeamAttitude::Friendly;

            return ETeamAttitude::Hostile;
        }
    );
}

