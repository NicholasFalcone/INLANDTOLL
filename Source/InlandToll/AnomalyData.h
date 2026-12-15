// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InspectionProp.h"
#include "ST_DialogueLine.h"
#include "AnomalyCheckRow.h"
#include "Anomaly/InteractableAnomaly.h"
#include "AnomalyData.generated.h"
	
UCLASS()
class INLANDTOLL_API UAnomalyData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection Data")
	FText InspectionName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection Data")
	FText InspectionDescription;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection Data")
	int32 InspectionID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection Data")
	FString AttachedSocketName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection Data")
	TSubclassOf<AInspectionProp> InspectionPropClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection Data")
	TSubclassOf<AInteractableAnomaly> InspectionAnomalyClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue Lines")
	TArray<FST_DialogueLine> InspectionDialogueLines;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anomaly Details")
	TArray<FAnomalyCheckRow> AnomalyCheckRows;
	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anomaly Check Row")
    int32 AnswerMaxScore = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anomaly Details")
	bool bIsDangerous = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anomaly Details")
	float RotationOffset;

public:
	UAnomalyData();
	~UAnomalyData();
};
