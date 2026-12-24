#include "CustomTimeline.h"

DECLARE_LOG_CATEGORY_EXTERN(LogCustomTimeline, Log, All);
DEFINE_LOG_CATEGORY(LogCustomTimeline)

void UCustomTimeline::AddInterpFloat(UCurveFloat* Curve, const FTimelineEvent Event)
{
	if (!Curve || !Event.IsBound())
	{
		UE_LOG(LogCustomTimeline, Warning, TEXT("Invalid curve or event in timeline %s!"), *GetName())
		return;
	}
	
	FTimelineEventData Data;
	Data.Event = Event;
	Data.Curve = Curve;
	Data.bTick = false;

	Events.Add(Data);
}

void UCustomTimeline::Play()
{
	for (FTimelineEventData& Event : Events)
		Event.bTick = true;

	bTick = true;
}

void UCustomTimeline::PlayFromStart()
{
	Elapsed = 0;
	Play();
}

void UCustomTimeline::Pause()
{
	for (FTimelineEventData& Event : Events)
		Event.bTick = false;

	bTick = false;
}

void UCustomTimeline::TickTimeline(const float DeltaTime)
{
	if (!bTick) return;
	
	Elapsed += DeltaTime * PlayRate;
	
	bTick = false;
	for (FTimelineEventData& Event : Events)
		if (Event.bTick)
		{
			TickTimelineEvent(Event);
			if (Event.bTick) bTick = true;
		}

	if (OnTick.IsBound()) OnTick.Broadcast();
	if (!bTick && OnFinished.IsBound()) OnFinished.Broadcast();
}

void UCustomTimeline::TickTimelineEvent(FTimelineEventData& Event)
{
	if (!Event.bTick)
		return;
	
	if (!Event.Event.IsBound() || !Event.Curve)
	{
		Event.bTick = false;
		return;
	}

	float MinTime = 0.0f;
	float MaxTime = 0.0f;
	Event.Curve->GetTimeRange(MinTime, MaxTime);
	
	const float CurrentValue = Event.Curve->GetFloatValue(FMath::Min(Elapsed, MaxTime));
	Event.Event.Execute(CurrentValue);

	if (Elapsed >= MaxTime)
		Event.bTick = false;
}
