
#pragma once

#include "CoreMinimal.h"
#include "AnomalyCheckRow.generated.h"

USTRUCT(BlueprintType)
struct INLANDTOLL_API FAnomalyCheckAnswer
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anomaly Check Row")
    FText Text;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anomaly Check Row")
    int32 Weight = 0;
};

USTRUCT(BlueprintType)
struct INLANDTOLL_API FAnomalyCheckRow
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anomaly Check Row")
    FText rowSentence;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anomaly Check Row")
    TArray<FAnomalyCheckAnswer> Answers;
};