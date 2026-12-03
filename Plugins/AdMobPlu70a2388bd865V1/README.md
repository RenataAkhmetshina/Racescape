# AdMob Plugin for Unreal Engine 5

Complete Google AdMob integration for Unreal Engine 5.3+ with full support for Banner, Interstitial, and Rewarded ads.

## Features

✅ **Banner Ads** - Top or Bottom positioning
✅ **Interstitial Ads** - Full-screen ads
✅ **Rewarded Ads** - Video ads with rewards
✅ **Test Ads Support** - Built-in Google test ad units
✅ **Easy Blueprint Integration** - No C++ knowledge required
✅ **Comprehensive Logging** - Debug mode for troubleshooting
✅ **Latest SDK** - Google Mobile Ads SDK 23.0.0

## Installation

### Method 1: Copy to Project Plugins

1. Copy the entire `AdMobPlugin` folder to your project's `Plugins` directory:
   ```
   [YourProject]/Plugins/AdMobPlugin/
   ```

2. If your project is **Blueprint-only**, convert it to C++:
   - In UE5: File → New C++ Class → None → Create
   - Close UE5
   - Right-click on `.uproject` → Generate Visual Studio project files

3. Open the project in UE5

4. Go to Edit → Plugins → Search for "AdMob"

5. Enable the plugin and restart the editor

### Method 2: Copy to Engine Plugins

1. Copy the `AdMobPlugin` folder to:
   ```
   [UnrealEngine]/Engine/Plugins/Marketplace/AdMobPlugin/
   ```

2. Restart Unreal Engine

## Configuration

### 1. Set Your AdMob App ID

Open `AdMobPlugin_UPL.xml` and replace the test App ID with your own:

```xml
<meta-data
    android:name="com.google.android.gms.ads.APPLICATION_ID"
    android:value="ca-app-pub-XXXXXXXXXXXXXXXX~YYYYYYYYYY"/>
```

### 2. Project Settings

No additional project settings required! Everything is configured automatically.

## Usage (Blueprint)

### Initialize AdMob

In your **Game Mode** or **Level Blueprint**, at **Event BeginPlay**:

```
Event BeginPlay
  ↓
Initialize AdMob
  - App Id: ca-app-pub-3940256099942544~3347511713 (test)
  - Use Test Ads: ✓ (checked)
```

### Banner Ads

**Show Banner:**
```
Show Banner Ad
  - Ad Unit Id: (leave empty for test ads)
  - Position: Bottom
```

**Hide Banner:**
```
Hide Banner Ad
```

### Interstitial Ads

**Load Interstitial:**
```
Event BeginPlay (or when you want to preload)
  ↓
Load Interstitial Ad
  - Ad Unit Id: (leave empty for test ads)
```

**Show Interstitial:**
```
Custom Event (e.g., Level Complete)
  ↓
Is Interstitial Ad Ready? → Branch
  ↓ True
  Show Interstitial Ad
  ↓ False
  Print String: "Ad not ready yet"
```

### Rewarded Ads

**Load Rewarded:**
```
Event BeginPlay (or when you want to preload)
  ↓
Load Rewarded Ad
  - Ad Unit Id: (leave empty for test ads)
```

**Show Rewarded:**
```
Custom Event (e.g., Watch Ad Button Clicked)
  ↓
Is Rewarded Ad Ready? → Branch
  ↓ True
  Show Rewarded Ad
  ↓ False
  Print String: "Ad not ready yet"
```

## Test Ad Unit IDs

The plugin automatically uses Google's test ad units when "Use Test Ads" is enabled:

- **Banner**: `ca-app-pub-3940256099942544/6300978111`
- **Interstitial**: `ca-app-pub-3940256099942544/1033173712`
- **Rewarded**: `ca-app-pub-3940256099942544/5224354917`
- **App ID**: `ca-app-pub-3940256099942544~3347511713`

## Using Real Ads

### 1. Create AdMob Account

1. Go to https://admob.google.com
2. Create an account
3. Create an app
4. Create ad units for Banner, Interstitial, and Rewarded ads

### 2. Update Plugin Configuration

Edit `AdMobPlugin_UPL.xml` and replace the App ID:

```xml
<meta-data
    android:name="com.google.android.gms.ads.APPLICATION_ID"
    android:value="ca-app-pub-YOUR_PUBLISHER_ID~YOUR_APP_ID"/>
```

### 3. Use Real Ad Unit IDs

In Blueprint, uncheck "Use Test Ads" and provide your real ad unit IDs:

```
Initialize AdMob
  - App Id: ca-app-pub-YOUR_PUBLISHER_ID~YOUR_APP_ID
  - Use Test Ads: ✗ (unchecked)

Show Banner Ad
  - Ad Unit Id: ca-app-pub-YOUR_PUBLISHER_ID/YOUR_BANNER_AD_UNIT
```

## Building for Android

### 1. Project Settings

**Platforms → Android → APK Packaging:**
- Package name: `com.yourcompany.yourgame`
- Minimum SDK: 21
- Target SDK: 33

**Platforms → Android → Advanced APK Packaging:**
- ✓ Configure the AdMob App ID in the UPL file (done automatically)

### 2. Package

1. File → Package Project → Android → Android (ASTC)
2. Wait for build to complete
3. Install APK on device: `adb install [path_to_apk]`

## Debugging

### Enable Debug Logging

```
Set Debug Logging
  - Enable: ✓
```

### Check Logs with ADB

```bash
adb logcat | grep -i "AdMob\|Ads"
```

**Successful initialization:**
```
D/AdMobHelper: AdMob initialized successfully!
D/AdMobHelper: Banner ad loaded successfully
```

**Common errors:**
```
E/AdMobHelper: Error code: 3 (No fill - normal with test ads)
E/AdMobHelper: Error code: 1 (Invalid request - check Ad Unit ID)
E/AdMobHelper: Error code: 2 (Network error - check internet)
```

## Troubleshooting

### Ads Not Showing

1. **Check internet connection** - Ads require active internet
2. **Wait a moment** - Ads take 1-5 seconds to load
3. **Enable debug logging** - Check logcat for errors
4. **Verify App ID** - Make sure it's set correctly in UPL file
5. **Use test ads first** - Ensure test ads work before using real ads

### "Module not found" Error

1. Make sure your project is C++ (not Blueprint-only)
2. Regenerate project files: Right-click `.uproject` → Generate VS files
3. Clean and rebuild: Delete `Intermediate`, `Binaries`, `Saved` folders

### Build Errors

1. Check Android SDK is installed (UE5 → Platforms → Android → SDK)
2. Try older SDK version: Edit `AdMobPlugin_UPL.xml`:
   ```xml
   com.google.android.gms:play-services-ads:22.6.0
   ```
3. Clean project and rebuild

## Advanced Features

### Set Test Device ID

Get your device ID from logcat:
```
I/Ads: Use RequestConfiguration.Builder().setTestDeviceIds(Arrays.asList("33BE2250B43518CCDA7DE426D04EE231"))
```

Then in Blueprint:
```
Set Test Device Id
  - Device Id: 33BE2250B43518CCDA7DE426D04EE231
```

### Custom Banner Position

```
Show Banner Ad
  - Ad Unit Id: (your ad unit)
  - Position: Top (or Bottom)
```

## Blueprint Function Reference

### Initialization
- **Initialize AdMob** - Initialize the AdMob SDK
  - `AppId` (String): Your AdMob App ID
  - `Use Test Ads` (Bool): Use Google test ads

### Banner Ads
- **Show Banner Ad** - Display a banner ad
  - `Ad Unit Id` (String): Your banner ad unit ID (empty for test)
  - `Position` (Enum): Top or Bottom
- **Hide Banner Ad** - Hide the banner ad

### Interstitial Ads
- **Load Interstitial Ad** - Preload an interstitial ad
  - `Ad Unit Id` (String): Your interstitial ad unit ID (empty for test)
- **Is Interstitial Ad Ready** - Check if ad is loaded
  - Returns: Bool
- **Show Interstitial Ad** - Display the interstitial ad

### Rewarded Ads
- **Load Rewarded Ad** - Preload a rewarded ad
  - `Ad Unit Id` (String): Your rewarded ad unit ID (empty for test)
- **Is Rewarded Ad Ready** - Check if ad is loaded
  - Returns: Bool
- **Show Rewarded Ad** - Display the rewarded ad

### Utilities
- **Set Test Device Id** - Add your device as test device
  - `Device Id` (String): Your test device ID
- **Set Debug Logging** - Enable/disable debug logs
  - `Enable` (Bool): Enable logging

## Example Blueprint Setup

### Complete Example: Main Menu with Ads

```
Event BeginPlay
  ↓
Initialize AdMob (App ID: test, Use Test Ads: true)
  ↓
Show Banner Ad (Ad Unit: empty, Position: Bottom)
  ↓
Load Interstitial Ad (Ad Unit: empty)

Button "Play" Clicked
  ↓
Is Interstitial Ad Ready? → Branch
  ↓ True
  Show Interstitial Ad
    ↓ (wait)
  Open Level
  ↓ False
  Open Level (skip ad)
```

## Support

For issues or questions:
1. Check the troubleshooting section
2. Enable debug logging and check logcat
3. Verify test ads work first
4. Check Google AdMob documentation: https://developers.google.com/admob

## License

This plugin is provided as-is. Feel free to modify for your needs.

## Credits

Created for Unreal Engine 5 developers struggling with AdMob integration.

---

**Note:** Always test with Google's test ad units during development to avoid policy violations!
