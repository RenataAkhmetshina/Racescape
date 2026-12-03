// Copyright Belaref Said, 2025. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AdMobLibrary.generated.h"

/**
 * Enum for Ad Types
 */
UENUM(BlueprintType)
enum class EAdMobAdType : uint8
{
	Banner UMETA(DisplayName = "Banner Ad"),
	Interstitial UMETA(DisplayName = "Interstitial Ad"),
	Rewarded UMETA(DisplayName = "Rewarded Ad")
};

/**
 * Enum for Banner Positions
 */
UENUM(BlueprintType)
enum class EAdMobBannerPosition : uint8
{
	Top UMETA(DisplayName = "Top"),
	Bottom UMETA(DisplayName = "Bottom")
};

/**
 * Blueprint Function Library for AdMob Integration
 */
UCLASS()
class ADMOBPLUGIN_API UAdMobLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	/**
	 * Initialize AdMob with your App ID
	 * @param AppId - Your AdMob App ID (e.g., ca-app-pub-XXXXXXXXXXXXXXXX~YYYYYYYYYY)
	 * @param bUseTestAds - Whether to use test ads (recommended for development)
	 */
	UFUNCTION(BlueprintCallable, Category = "AdMob")
	static void InitializeAdMob(const FString& AppId, bool bUseTestAds = true);
	
	/**
	 * Show Banner Ad
	 * @param AdUnitId - Your Banner Ad Unit ID
	 * @param Position - Position of the banner (Top or Bottom)
	 */
	UFUNCTION(BlueprintCallable, Category = "AdMob|Banner")
	static void ShowBannerAd(const FString& AdUnitId, EAdMobBannerPosition Position = EAdMobBannerPosition::Bottom);
	
	/**
	 * Hide Banner Ad
	 */
	UFUNCTION(BlueprintCallable, Category = "AdMob|Banner")
	static void HideBannerAd();
	
	/**
	 * Load Interstitial Ad
	 * @param AdUnitId - Your Interstitial Ad Unit ID
	 */
	UFUNCTION(BlueprintCallable, Category = "AdMob|Interstitial")
	static void LoadInterstitialAd(const FString& AdUnitId);
	
	/**
	 * Check if Interstitial Ad is ready to show
	 * @return True if ad is loaded and ready
	 */
	UFUNCTION(BlueprintPure, Category = "AdMob|Interstitial")
	static bool IsInterstitialAdReady();
	
	/**
	 * Show Interstitial Ad (must be loaded first)
	 */
	UFUNCTION(BlueprintCallable, Category = "AdMob|Interstitial")
	static void ShowInterstitialAd();
	
	/**
	 * Load Rewarded Ad
	 * @param AdUnitId - Your Rewarded Ad Unit ID
	 */
	UFUNCTION(BlueprintCallable, Category = "AdMob|Rewarded")
	static void LoadRewardedAd(const FString& AdUnitId);
	
	/**
	 * Check if Rewarded Ad is ready to show
	 * @return True if ad is loaded and ready
	 */
	UFUNCTION(BlueprintPure, Category = "AdMob|Rewarded")
	static bool IsRewardedAdReady();
	
	/**
	 * Show Rewarded Ad (must be loaded first)
	 */
	UFUNCTION(BlueprintCallable, Category = "AdMob|Rewarded")
	static void ShowRewardedAd();

	/**
	* Returns true ONCE after the user has watched the rewarded ad and earned the reward.
	*/
	UFUNCTION(BlueprintCallable, Category = "AdMob|Rewarded")
	static bool ConsumeRewardEarned();

	/**
	* Returns true ONCE after the rewarded ad was closed (or failed to show).
	*/
	UFUNCTION(BlueprintCallable, Category = "AdMob|Rewarded")
	static bool ConsumeRewardedAdClosed();
	
	/**
	 * Set Test Device ID for testing
	 * @param DeviceId - Your test device ID (get from logcat)
	 */
	UFUNCTION(BlueprintCallable, Category = "AdMob")
	static void SetTestDeviceId(const FString& DeviceId);

	/**
	 * Enable/Disable debug logging
	 * @param bEnable - Enable or disable logs
	 */
	UFUNCTION(BlueprintCallable, Category = "AdMob")
	static void SetDebugLogging(bool bEnable);
};
