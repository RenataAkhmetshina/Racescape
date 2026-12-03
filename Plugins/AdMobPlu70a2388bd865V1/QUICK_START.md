# Quick Start Guide - AdMob Plugin
## Get Ads Running in 5 Minutes!

---

## ⚡ Step 1: Install Plugin (2 minutes)

1. Copy `AdMobPlugin` folder to `[YourProject]/Plugins/`

2. If Blueprint-only project:
   - File → New C++ Class → None → Create
   - Close UE5
   - Right-click `.uproject` → Generate VS project files

3. Open UE5

4. Edit → Plugins → Search "AdMob" → Enable → Restart

---

## ⚡ Step 2: Initialize in Blueprint (1 minute)

**Game Mode or Level Blueprint:**

```
Event BeginPlay
  ↓
Initialize AdMob
  • App Id: ca-app-pub-3940256099942544~3347511713
  • Use Test Ads: ✓ (checked)
```

---

## ⚡ Step 3: Show Banner Ad (1 minute)

```
Event BeginPlay
  ↓
Initialize AdMob (step 2)
  ↓
Show Banner Ad
  • Ad Unit Id: (leave empty)
  • Position: Bottom
```

---

## ⚡ Step 4: Package & Test (1 minute)

1. File → Package Project → Android → Android (ASTC)
2. Wait for build
3. Install: `adb install [path_to_apk]`
4. Run and see the test banner ad!

---

## ✅ That's It!

You now have working AdMob ads in your UE5 game!

### Next Steps:

**For Interstitial Ads:**
```
Load Interstitial Ad (at BeginPlay)
  ↓
Is Interstitial Ad Ready? → Show Interstitial Ad (when needed)
```

**For Rewarded Ads:**
```
Load Rewarded Ad (at BeginPlay)
  ↓
Is Rewarded Ad Ready? → Show Rewarded Ad (when button clicked)
```

---

## 🐛 If Ads Don't Show:

1. Enable debug: `Set Debug Logging (true)`
2. Check logs: `adb logcat | grep AdMob`
3. Wait 2-5 seconds after showing ad
4. Verify internet connection

---

## 📚 For More Details:

- Full documentation: See `README.md`
- Arabic guide: See `README_AR.md`
- Troubleshooting: Check the docs

---

**Happy Coding!** 🎮
