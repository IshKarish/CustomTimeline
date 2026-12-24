#pragma once

#include "CoreMinimal.h"
#include "Curves/CurveFloat.h"
#include "CustomTimeline.generated.h"

DECLARE_DYNAMIC_DELEGATE_OneParam(FTimelineEvent, float, Value);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTick);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFinished);

USTRUCT()
struct FTimelineEventData
{
	GENERATED_BODY()

	UPROPERTY() FTimelineEvent Event;
	UPROPERTY() UCurveFloat* Curve;
	bool bTick;
};

UCLASS(BlueprintType)
class CUSTOMTIMELINE_API UCustomTimeline : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Setup") void AddInterpFloat(UCurveFloat* Curve, FTimelineEvent Event);
	UFUNCTION(BlueprintCallable, Category="Setup") void SetPlayRate(const float InPlayRate) { PlayRate = InPlayRate; }

	UFUNCTION(BlueprintCallable, Category="Control") void Play();
	UFUNCTION(BlueprintCallable, Category="Control") void PlayFromStart();
	UFUNCTION(BlueprintCallable, Category="Control") void Pause();
	UFUNCTION(BlueprintCallable, Category="Control") void SetNewTime(const float Time)  { Elapsed = Time; }

	UFUNCTION(BlueprintCallable, Category="Control") void TickTimeline(const float DeltaTime);
	
	UFUNCTION(BlueprintPure, Category="Getters") bool IsPlaying() const { return bTick; }

	UPROPERTY(BlueprintAssignable, Category="Events") FOnTick OnTick;
	UPROPERTY(BlueprintAssignable, Category="Events") FOnFinished OnFinished;
	
private:
	UFUNCTION() void TickTimelineEvent(FTimelineEventData& Event);
	
	float Elapsed = 0.f;
	float PlayRate = 1.f;
	bool bTick = false;;
	
	UPROPERTY() TArray<FTimelineEventData> Events;
};
