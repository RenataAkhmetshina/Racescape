// Copyright Belaref Said, 2025. All Rights Reserved.

#include "AdMobLibrary.h"

#if PLATFORM_ANDROID
#include "Android/AndroidJNI.h"
#include "Android/AndroidApplication.h"
#endif

static bool bDebugLogging = true;

#define ADMOB_LOG(Format, ...) \
	if (bDebugLogging) \
	{ \
		UE_LOG(LogTemp, Log, TEXT("AdMob: " Format), ##__VA_ARGS__); \
	}

#if PLATFORM_ANDROID
static bool CallJavaBoolMethod(const char* MethodName)
{
        bool bResult = false;
        if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
        {
                jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
                if (Class != nullptr)
                {
                        jmethodID Method = Env->GetStaticMethodID(Class, MethodName, "()Z");
                        if (Method != nullptr)
                        {
                                bResult = (Env->CallStaticBooleanMethod(Class, Method) == JNI_TRUE);
                        }
                        Env->DeleteLocalRef(Class);
                }
        }
        return bResult;
}
#endif

void UAdMobLibrary::InitializeAdMob(const FString& AppId, bool bUseTestAds)
{
	ADMOB_LOG("InitializeAdMob called with AppId: %s, UseTestAds: %d", *AppId, bUseTestAds);
	
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring jAppId = Env->NewStringUTF(TCHAR_TO_UTF8(*AppId));
		jboolean jUseTestAds = bUseTestAds;
		
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "initializeAdMob", "(Ljava/lang/String;Z)V");
			if (Method != nullptr)
			{
				Env->CallStaticVoidMethod(Class, Method, jAppId, jUseTestAds);
				ADMOB_LOG("AdMob initialized successfully");
			}
			else
			{
				ADMOB_LOG("ERROR: initializeAdMob method not found");
			}
			Env->DeleteLocalRef(Class);
		}
		else
		{
			ADMOB_LOG("ERROR: AdMobHelper class not found");
		}
		
		Env->DeleteLocalRef(jAppId);
	}
#else
	ADMOB_LOG("AdMob is only supported on Android platform");
#endif
}

void UAdMobLibrary::ShowBannerAd(const FString& AdUnitId, EAdMobBannerPosition Position)
{
	ADMOB_LOG("ShowBannerAd called with AdUnitId: %s, Position: %d", *AdUnitId, (int32)Position);
	
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring jAdUnitId = Env->NewStringUTF(TCHAR_TO_UTF8(*AdUnitId));
		jint jPosition = (int32)Position;
		
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "showBannerAd", "(Ljava/lang/String;I)V");
			if (Method != nullptr)
			{
				Env->CallStaticVoidMethod(Class, Method, jAdUnitId, jPosition);
				ADMOB_LOG("Banner ad shown successfully");
			}
			else
			{
				ADMOB_LOG("ERROR: showBannerAd method not found");
			}
			Env->DeleteLocalRef(Class);
		}
		else
		{
			ADMOB_LOG("ERROR: AdMobHelper class not found");
		}
		
		Env->DeleteLocalRef(jAdUnitId);
	}
#endif
}

void UAdMobLibrary::HideBannerAd()
{
	ADMOB_LOG("HideBannerAd called");
	
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "hideBannerAd", "()V");
			if (Method != nullptr)
			{
				Env->CallStaticVoidMethod(Class, Method);
				ADMOB_LOG("Banner ad hidden successfully");
			}
			Env->DeleteLocalRef(Class);
		}
	}
#endif
}

void UAdMobLibrary::LoadInterstitialAd(const FString& AdUnitId)
{
	ADMOB_LOG("LoadInterstitialAd called with AdUnitId: %s", *AdUnitId);
	
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring jAdUnitId = Env->NewStringUTF(TCHAR_TO_UTF8(*AdUnitId));
		
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "loadInterstitialAd", "(Ljava/lang/String;)V");
			if (Method != nullptr)
			{
				Env->CallStaticVoidMethod(Class, Method, jAdUnitId);
				ADMOB_LOG("Loading interstitial ad...");
			}
			Env->DeleteLocalRef(Class);
		}
		
		Env->DeleteLocalRef(jAdUnitId);
	}
#endif
}

bool UAdMobLibrary::IsInterstitialAdReady()
{
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "isInterstitialAdReady", "()Z");
			if (Method != nullptr)
			{
				jboolean result = Env->CallStaticBooleanMethod(Class, Method);
				Env->DeleteLocalRef(Class);
				return result;
			}
			Env->DeleteLocalRef(Class);
		}
	}
#endif
	return false;
}

void UAdMobLibrary::ShowInterstitialAd()
{
	ADMOB_LOG("ShowInterstitialAd called");
	
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "showInterstitialAd", "()V");
			if (Method != nullptr)
			{
				Env->CallStaticVoidMethod(Class, Method);
				ADMOB_LOG("Showing interstitial ad...");
			}
			Env->DeleteLocalRef(Class);
		}
	}
#endif
}

void UAdMobLibrary::LoadRewardedAd(const FString& AdUnitId)
{
	ADMOB_LOG("LoadRewardedAd called with AdUnitId: %s", *AdUnitId);
	
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring jAdUnitId = Env->NewStringUTF(TCHAR_TO_UTF8(*AdUnitId));
		
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "loadRewardedAd", "(Ljava/lang/String;)V");
			if (Method != nullptr)
			{
				Env->CallStaticVoidMethod(Class, Method, jAdUnitId);
				ADMOB_LOG("Loading rewarded ad...");
			}
			Env->DeleteLocalRef(Class);
		}
		
		Env->DeleteLocalRef(jAdUnitId);
	}
#endif
}

bool UAdMobLibrary::IsRewardedAdReady()
{
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "isRewardedAdReady", "()Z");
			if (Method != nullptr)
			{
				jboolean result = Env->CallStaticBooleanMethod(Class, Method);
				Env->DeleteLocalRef(Class);
				return result;
			}
			Env->DeleteLocalRef(Class);
		}
	}
#endif
	return false;
}

void UAdMobLibrary::ShowRewardedAd()
{
	ADMOB_LOG("ShowRewardedAd called");
	
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "showRewardedAd", "()V");
			if (Method != nullptr)
			{
				Env->CallStaticVoidMethod(Class, Method);
				ADMOB_LOG("Showing rewarded ad...");
			}
			Env->DeleteLocalRef(Class);
		}
	}
#endif
}

bool UAdMobLibrary::ConsumeRewardEarned()
{
#if PLATFORM_ANDROID
        return CallJavaBoolMethod("consumeRewardEarned");
#else
        return false;
#endif
}

bool UAdMobLibrary::ConsumeRewardedAdClosed()
{
#if PLATFORM_ANDROID
        return CallJavaBoolMethod("consumeRewardedClosed");
#else
        return false;
#endif
}

void UAdMobLibrary::SetTestDeviceId(const FString& DeviceId)
{
	ADMOB_LOG("SetTestDeviceId called with DeviceId: %s", *DeviceId);
	
#if PLATFORM_ANDROID
	if (JNIEnv* Env = FAndroidApplication::GetJavaEnv())
	{
		jstring jDeviceId = Env->NewStringUTF(TCHAR_TO_UTF8(*DeviceId));
		
		jclass Class = FAndroidApplication::FindJavaClass("com/epicgames/unreal/AdMobHelper");
		if (Class != nullptr)
		{
			jmethodID Method = Env->GetStaticMethodID(Class, "setTestDeviceId", "(Ljava/lang/String;)V");
			if (Method != nullptr)
			{
				Env->CallStaticVoidMethod(Class, Method, jDeviceId);
				ADMOB_LOG("Test device ID set successfully");
			}
			Env->DeleteLocalRef(Class);
		}
		
		Env->DeleteLocalRef(jDeviceId);
	}
#endif
}

void UAdMobLibrary::SetDebugLogging(bool bEnable)
{
	bDebugLogging = bEnable;
	ADMOB_LOG("Debug logging %s", bEnable ? TEXT("enabled") : TEXT("disabled"));
}
