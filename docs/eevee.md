# Vitrine beside EeveeSpotify

This build is made for an IPA that already carries EeveeSpotify. Eevee keeps everything it does. Where Vitrine does
the same job as Eevee, Vitrine stands aside while Eevee is in the app (`SGEeveePresent()` in `Core/SGPrefs.m`: its
dylib in `Frameworks/`, or loaded).

## Stands aside

| Vitrine | Why |
|---|---|
| Hide ads, Hide upsells, Spoof Premium | Eevee owns ads, upsells and Premium. The three switches read off whatever is stored. |
| Control haptics (`Shared/Haptics/ControlHaptics.x`) | Eevee taps for the same controls; both would be two taps for one press. |
| Link cleaning (`Shared/Privacy/CleanLinks.x`) | Eevee cleans the same links. |
| Lyrics and SponsorBlock | While Eevee's are on (already so before this build). |

## Left to you: Redesigned UI beside Eevee's own look

Eevee has its own look options (Liquid Glass, tab bar, now playing bar, player, playlist, home gradient). They hook
the same Spotify screens as Vitrine's Redesigned UI, and two looks on one screen draw over each other. Eevee's glass
only runs from iOS 26 and only when it is switched on in Eevee's settings. If Redesigned UI is on, keep those Eevee
options off.

## Spotify 9.2 and later

Checked against the 9.2.2 binary: Spotify removed or rebuilt `SPTEncoreIconView`, `SPTBarOverlayPresentationTransition`
and Encore's `MarqueeLabel`, which seven files of the Redesigned UI (tab bar, now playing bar, player controls and
footer, player morph, search field) stand on, and `SPTCollectionPlatformImplementation` (head gestures). They have no
one-to-one successor, so on 9.2 and later `SGSpotifyLooksUnavailable()` turns both looks off (`SGNativeUI()`,
`SGRedesignedUI()`, and the Redesigned UI switch reads off). Everything that does not draw on Spotify's screens ran
against the same check: 224 of the 225 selectors it hooks on classes still there are in the binary. The one absent is
`subscribeCollectionStateForURL:inContext:completion:` (artist follow, Redesigned UI only). Head gestures find no
class and do nothing. This is a check of names, not of behaviour: nothing here was run on a device.

## Runs beside Eevee as it is

Live Activity, Music Haptics, Connect discovery, audio effects, listening stats, AutoMix, artist block, head gestures,
animated artwork, app icons, fonts, privacy (telemetry), local files, Mod Settings.

Not proven without a device: Mod Settings and Eevee's settings both add to Spotify's Settings page, `Links.x` and
Eevee both normalize `spotify://` links (the result is the same), and the App Groups shim does what `zxPluginsInject`
in the same IPA already does.
