// Fill out your copyright notice in the Description page of Project Settings.

#include "HealthBarWidget.h"
#include "HealthComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"
#include "Engine/World.h"

void UHealthBarWidget::InitializeHealthBar(UHealthComponent* InHealthComp)
{
	// Unbind from any previous component first
	if (TrackedHealthComp)
	{
		TrackedHealthComp->OnHealthChanged.RemoveDynamic(this, &UHealthBarWidget::HandleHealthChanged);
	}

	TrackedHealthComp = InHealthComp;

	if (TrackedHealthComp)
	{
		TrackedHealthComp->OnHealthChanged.AddDynamic(this, &UHealthBarWidget::HandleHealthChanged);

		// Snap both bars to starting HP so the ghost bar doesn't drain on spawn
		const float StartPercent = TrackedHealthComp->GetHealthPercent();
		TargetHealthPercent = StartPercent;
		TrailHealthPercent = StartPercent;

		if (DamageTrailBar)
		{
			DamageTrailBar->SetPercent(TrailHealthPercent);
		}

		UpdateHealthDisplay(TrackedHealthComp->GetCurrentHealth(), TrackedHealthComp->GetMaxHealth(), 0.0f);
	}
}

void UHealthBarWidget::HandleHealthChanged(float CurrentHealth, float MaxHealth, float DamageDealt)
{
	UpdateHealthDisplay(CurrentHealth, MaxHealth, DamageDealt);
}

void UHealthBarWidget::UpdateHealthDisplay(float CurrentHealth, float MaxHealth, float DamageDealt)
{
	const float Percent = (MaxHealth > 0.0f) ? FMath::Clamp(CurrentHealth / MaxHealth, 0.0f, 1.0f) : 0.0f;
	TargetHealthPercent = Percent;

	if (HealthBar)
	{
		HealthBar->SetPercent(Percent);
	}

	// On damage: pause the ghost bar briefly before draining. On heal: snap ghost bar up immediately.
	if (Percent < TrailHealthPercent)
	{
		TrailDelayRemaining = TrailDelayDuration;
	}
	else
	{
		TrailHealthPercent = Percent;
		if (DamageTrailBar)
		{
			DamageTrailBar->SetPercent(TrailHealthPercent);
		}
	}

	if (HealthText)
	{
		const FString FormattedHP = FString::Printf(TEXT("%.0f / %.0f"), CurrentHealth, MaxHealth);
		HealthText->SetText(FText::FromString(FormattedHP));
	}

	if (DamageText && DamageDealt > 0.0f)
	{
		const FString FormattedDmg = FString::Printf(TEXT("-%.0f"), DamageDealt);
		DamageText->SetText(FText::FromString(FormattedDmg));
		DamageText->SetVisibility(ESlateVisibility::HitTestInvisible);

		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimer(
				HideDamageTimerHandle,
				this,
				&UHealthBarWidget::HideDamageText,
				0.8f,
				false
			);
		}
	}
}

void UHealthBarWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!DamageTrailBar || TrailHealthPercent <= TargetHealthPercent)
	{
		return;
	}

	if (TrailDelayRemaining > 0.0f)
	{
		TrailDelayRemaining -= InDeltaTime;
		return;
	}

	TrailHealthPercent = FMath::FInterpTo(TrailHealthPercent, TargetHealthPercent, InDeltaTime, TrailInterpSpeed);

	if (FMath::IsNearlyEqual(TrailHealthPercent, TargetHealthPercent, 0.001f))
	{
		TrailHealthPercent = TargetHealthPercent;
	}

	DamageTrailBar->SetPercent(TrailHealthPercent);
}

void UHealthBarWidget::NativeDestruct()
{
	if (TrackedHealthComp)
	{
		TrackedHealthComp->OnHealthChanged.RemoveDynamic(this, &UHealthBarWidget::HandleHealthChanged);
	}

	Super::NativeDestruct();
}

void UHealthBarWidget::HideDamageText()
{
	if (DamageText)
	{
		DamageText->SetVisibility(ESlateVisibility::Hidden);
	}
}