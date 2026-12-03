// Copyright Belaref Said, 2025. All Rights Reserved.
package com.epicgames.unreal;

import android.app.Activity;
import android.util.Log;
import android.view.Gravity;
import android.view.View;
import android.widget.FrameLayout;
import androidx.annotation.NonNull;

import com.google.android.gms.ads.AdError;
import com.google.android.gms.ads.AdRequest;
import com.google.android.gms.ads.AdSize;
import com.google.android.gms.ads.AdView;
import com.google.android.gms.ads.FullScreenContentCallback;
import com.google.android.gms.ads.LoadAdError;
import com.google.android.gms.ads.MobileAds;
import com.google.android.gms.ads.RequestConfiguration;
import com.google.android.gms.ads.initialization.InitializationStatus;
import com.google.android.gms.ads.initialization.OnInitializationCompleteListener;
import com.google.android.gms.ads.interstitial.InterstitialAd;
import com.google.android.gms.ads.interstitial.InterstitialAdLoadCallback;
import com.google.android.gms.ads.rewarded.RewardedAd;
import com.google.android.gms.ads.rewarded.RewardedAdLoadCallback;

import java.util.Arrays;
import java.util.ArrayList;
import java.util.List;

public class AdMobHelper {
    private static final String TAG = "AdMobHelper";
    
    private static Activity activity;
    private static AdView bannerAdView;
    private static InterstitialAd interstitialAd;
    private static RewardedAd rewardedAd;
    private static boolean isInitialized = false;
    private static boolean useTestAds = true;
    private static String testDeviceId = "";
    private static volatile boolean rewardEarned = false;
    private static volatile boolean rewardedClosed = false;
    
    // Test Ad Unit IDs from Google
    private static final String TEST_BANNER_AD_UNIT_ID = "ca-app-pub-3940256099942544/6300978111";
    private static final String TEST_INTERSTITIAL_AD_UNIT_ID = "ca-app-pub-3940256099942544/1033173712";
    private static final String TEST_REWARDED_AD_UNIT_ID = "ca-app-pub-3940256099942544/5224354917";
    
    public static void initializeAdMob(String appId, boolean useTestAds) {
        Log.d(TAG, "initializeAdMob called with appId: " + appId + ", useTestAds: " + useTestAds);
        
        activity = GameActivity.adMobActivity;
        AdMobHelper.useTestAds = useTestAds;
        
        if (activity != null) {
            activity.runOnUiThread(new Runnable() {
                @Override
                public void run() {
                    try {
                        // Configure test devices if needed
                        if (useTestAds) {
                            List<String> testDeviceIds = new ArrayList<>();
                            testDeviceIds.add(AdRequest.DEVICE_ID_EMULATOR);
                            
                            if (!testDeviceId.isEmpty()) {
                                testDeviceIds.add(testDeviceId);
                            }
                            
                            RequestConfiguration configuration = new RequestConfiguration.Builder()
                                .setTestDeviceIds(testDeviceIds)
                                .build();
                            MobileAds.setRequestConfiguration(configuration);
                            Log.d(TAG, "Test devices configured: " + testDeviceIds.toString());
                        }
                        
                        // Initialize Mobile Ads SDK
                        MobileAds.initialize(activity, new OnInitializationCompleteListener() {
                            @Override
                            public void onInitializationComplete(InitializationStatus initializationStatus) {
                                isInitialized = true;
                                Log.d(TAG, "AdMob initialized successfully!");
                                Log.d(TAG, "Initialization status: " + initializationStatus.toString());
                            }
                        });
                    } catch (Exception e) {
                        Log.e(TAG, "Error initializing AdMob: " + e.getMessage());
                        e.printStackTrace();
                    }
                }
            });
        } else {
            Log.e(TAG, "Activity is null, cannot initialize AdMob");
        }
    }
    
    public static void setTestDeviceId(String deviceId) {
        Log.d(TAG, "setTestDeviceId: " + deviceId);
        testDeviceId = deviceId;
    }
    
    public static void showBannerAd(String adUnitId, int position) {
        Log.d(TAG, "showBannerAd called with adUnitId: " + adUnitId + ", position: " + position);
        
        if (activity == null) {
            Log.e(TAG, "Activity is null");
            return;
        }
        
        // Use test ad unit if in test mode
        final String finalAdUnitId = useTestAds ? TEST_BANNER_AD_UNIT_ID : adUnitId;
        Log.d(TAG, "Using ad unit ID: " + finalAdUnitId);
        
        activity.runOnUiThread(new Runnable() {
            @Override
            public void run() {
                try {
                    // Remove existing banner if any
                    if (bannerAdView != null) {
                        hideBannerAd();
                    }
                    
                    // Create banner ad
                    bannerAdView = new AdView(activity);
                    bannerAdView.setAdUnitId(finalAdUnitId);
                    bannerAdView.setAdSize(AdSize.BANNER);
                    
                    // Add to layout
                    FrameLayout.LayoutParams layoutParams = new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        FrameLayout.LayoutParams.WRAP_CONTENT
                    );
                    
                    // Set position (0 = top, 1 = bottom)
                    layoutParams.gravity = (position == 0) ? Gravity.TOP : Gravity.BOTTOM;
                    
                    activity.addContentView(bannerAdView, layoutParams);
                    
                    // Load ad
                    AdRequest adRequest = new AdRequest.Builder().build();
                    bannerAdView.loadAd(adRequest);
                    
                    Log.d(TAG, "Banner ad created and loading...");
                } catch (Exception e) {
                    Log.e(TAG, "Error showing banner ad: " + e.getMessage());
                    e.printStackTrace();
                }
            }
        });
    }
    
    public static void hideBannerAd() {
        Log.d(TAG, "hideBannerAd called");
        
        if (activity == null) {
            return;
        }
        
        activity.runOnUiThread(new Runnable() {
            @Override
            public void run() {
                try {
                    if (bannerAdView != null) {
                        if (bannerAdView.getParent() instanceof FrameLayout) {
                            ((FrameLayout) bannerAdView.getParent()).removeView(bannerAdView);
                        }
                        bannerAdView.destroy();
                        bannerAdView = null;
                        Log.d(TAG, "Banner ad hidden and destroyed");
                    }
                } catch (Exception e) {
                    Log.e(TAG, "Error hiding banner ad: " + e.getMessage());
                    e.printStackTrace();
                }
            }
        });
    }
    
    public static void loadInterstitialAd(String adUnitId) {
        Log.d(TAG, "loadInterstitialAd called with adUnitId: " + adUnitId);
        
        if (activity == null) {
            Log.e(TAG, "Activity is null");
            return;
        }
        
        // Use test ad unit if in test mode
        final String finalAdUnitId = useTestAds ? TEST_INTERSTITIAL_AD_UNIT_ID : adUnitId;
        Log.d(TAG, "Using ad unit ID: " + finalAdUnitId);
        
        activity.runOnUiThread(new Runnable() {
            @Override
            public void run() {
                try {
                    AdRequest adRequest = new AdRequest.Builder().build();
                    
                    InterstitialAd.load(activity, finalAdUnitId, adRequest,
                        new InterstitialAdLoadCallback() {
                            @Override
                            public void onAdLoaded(@NonNull InterstitialAd ad) {
                                interstitialAd = ad;
                                Log.d(TAG, "Interstitial ad loaded successfully");
                                
                                // Set callbacks
                                interstitialAd.setFullScreenContentCallback(new FullScreenContentCallback() {
                                    @Override
                                    public void onAdDismissedFullScreenContent() {
                                        Log.d(TAG, "Interstitial ad dismissed");
                                        interstitialAd = null;
                                    }
                                    
                                    @Override
                                    public void onAdFailedToShowFullScreenContent(AdError adError) {
                                        Log.e(TAG, "Interstitial ad failed to show: " + adError.getMessage());
                                        interstitialAd = null;
                                    }
                                    
                                    @Override
                                    public void onAdShowedFullScreenContent() {
                                        Log.d(TAG, "Interstitial ad showed");
                                    }
                                });
                            }
                            
                            @Override
                            public void onAdFailedToLoad(@NonNull LoadAdError loadAdError) {
                                Log.e(TAG, "Interstitial ad failed to load: " + loadAdError.getMessage());
                                Log.e(TAG, "Error code: " + loadAdError.getCode());
                                interstitialAd = null;
                            }
                        });
                } catch (Exception e) {
                    Log.e(TAG, "Error loading interstitial ad: " + e.getMessage());
                    e.printStackTrace();
                }
            }
        });
    }
    
    public static boolean isInterstitialAdReady() {
        boolean ready = (interstitialAd != null);
        Log.d(TAG, "isInterstitialAdReady: " + ready);
        return ready;
    }
    
    public static void showInterstitialAd() {
        Log.d(TAG, "showInterstitialAd called");
        
        if (activity == null) {
            Log.e(TAG, "Activity is null");
            return;
        }
        
        activity.runOnUiThread(new Runnable() {
            @Override
            public void run() {
                try {
                    if (interstitialAd != null) {
                        interstitialAd.show(activity);
                        Log.d(TAG, "Showing interstitial ad");
                    } else {
                        Log.w(TAG, "Interstitial ad is not ready");
                    }
                } catch (Exception e) {
                    Log.e(TAG, "Error showing interstitial ad: " + e.getMessage());
                    e.printStackTrace();
                }
            }
        });
    }
    
    public static void loadRewardedAd(String adUnitId) {
        Log.d(TAG, "loadRewardedAd called with adUnitId: " + adUnitId);
        
        if (activity == null) {
            Log.e(TAG, "Activity is null");
            return;
        }
        
        // Use test ad unit if in test mode
        final String finalAdUnitId = useTestAds ? TEST_REWARDED_AD_UNIT_ID : adUnitId;
        Log.d(TAG, "Using ad unit ID: " + finalAdUnitId);
        
        activity.runOnUiThread(new Runnable() {
            @Override
            public void run() {
                try {
                    AdRequest adRequest = new AdRequest.Builder().build();
                    
                    RewardedAd.load(activity, finalAdUnitId, adRequest,
                        new RewardedAdLoadCallback() {
                            @Override
                            public void onAdLoaded(@NonNull RewardedAd ad) {
                                rewardedAd = ad;
                                Log.d(TAG, "Rewarded ad loaded successfully");
                                
                                // Set callbacks
                                rewardedAd.setFullScreenContentCallback(new FullScreenContentCallback() {
                                    @Override
                                    public void onAdDismissedFullScreenContent() {
                                        Log.d(TAG, "Rewarded ad dismissed");
                                        rewardedClosed = true;
                                        rewardedAd = null;
                                    }
                                    
                                    @Override
                                    public void onAdFailedToShowFullScreenContent(AdError adError) {
                                        Log.e(TAG, "Rewarded ad failed to show: " + adError.getMessage());
                                        rewardedClosed = true;
                                        rewardedAd = null;
                                    }
                                    
                                    @Override
                                    public void onAdShowedFullScreenContent() {
                                        Log.d(TAG, "Rewarded ad showed");
                                    }
                                });
                            }
                            
                            @Override
                            public void onAdFailedToLoad(@NonNull LoadAdError loadAdError) {
                                Log.e(TAG, "Rewarded ad failed to load: " + loadAdError.getMessage());
                                Log.e(TAG, "Error code: " + loadAdError.getCode());
                                rewardedAd = null;
                            }
                        });
                } catch (Exception e) {
                    Log.e(TAG, "Error loading rewarded ad: " + e.getMessage());
                    e.printStackTrace();
                }
            }
        });
    }
    
    public static boolean isRewardedAdReady() {
        boolean ready = (rewardedAd != null);
        Log.d(TAG, "isRewardedAdReady: " + ready);
        return ready;
    }
    
    public static void showRewardedAd() {
        Log.d(TAG, "showRewardedAd called");
        
        if (activity == null) {
            Log.e(TAG, "Activity is null");
            return;
        }
        
        activity.runOnUiThread(new Runnable() {
            @Override
            public void run() {
                try {
                    if (rewardedAd != null) {
                        rewardEarned = false;
                        rewardedClosed = false;
                        rewardedAd.show(activity, rewardItem -> {
                            Log.d(TAG, "User earned reward: " + rewardItem.getAmount() + " " + rewardItem.getType());
                            rewardEarned = true;
                        });
                        Log.d(TAG, "Showing rewarded ad");
                    } else {
                        Log.w(TAG, "Rewarded ad is not ready");
                    }
                } catch (Exception e) {
                    Log.e(TAG, "Error showing rewarded ad: " + e.getMessage());
                    e.printStackTrace();
                }
            }
        });
    }
    public static boolean consumeRewardEarned() {
        boolean value = rewardEarned;
        rewardEarned = false;
        return value;
    }

    public static boolean consumeRewardedClosed() {
        boolean value = rewardedClosed;
        rewardedClosed = false;
        return value;
    }
}
