// Fill out your copyright notice in the Description page of Project Settings.


#include "TableUI.h"


bool UTableUI::UpdateAnomaly(const UAnomalyData* currentInspectionData)
{
    if (!currentInspectionData)
    {
        UE_LOG(LogTemp, Error, TEXT("Cannot update tablet: inspection data is unavailable."));
        return false;
    }

    bSheetCompiled = false;
    CallUpdateAnomaly(currentInspectionData);
    return true;
}

void UTableUI::RemoveSheet()
{
    OnSheetRemoved.Broadcast();
    bSheetCompiled = false;
}

void UTableUI::EnableSheet()
{
    OnSheetEnabled.Broadcast();
}

int32 UTableUI::GetSheetScore(){
    return SheetScore;
}