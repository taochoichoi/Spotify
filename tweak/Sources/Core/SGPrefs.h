// The mod's own settings, in Spotify's NSUserDefaults. Every key is declared by the feature that
// owns it, in that feature's header, and starts with "spotifyglass.": Reset all settings on the Mod
// page sweeps by that prefix and knows no key by name. The accessors here are what the hooks and the
// pages share.
#import <Foundation/Foundation.h>

// Set by the reset, after the sweep: an unset switch then reads off rather than the way the build
// came, so a reset is stock Spotify, for every switch there is and every one added later.
#define SGKeyStock @"spotifyglass.stock"

BOOL SGFlag(NSString *key, BOOL fallback);
BOOL SGEnabled(NSString *key);   // an unset switch is on
BOOL SGHidden(NSString *key);    // an unset switch is off

// EeveeSpotify is in the app (its dylib in the bundle, or loaded). Where Vitrine and Eevee do the same job,
// Eevee keeps it: Vitrine's ads, upsells and Premium, its control haptics and its link cleaning stay off.
// See docs/eevee.md.
BOOL SGEeveePresent(void);
// The switches that stay off while Eevee is present, whatever is stored: SGFlag answers NO for them.
BOOL SGEeveeOwnsSwitch(NSString *key);

// Spotify 9.2 or later. Its Encore icon view, bottom bar overlay transition and marquee label are gone or rebuilt,
// the classes both of Vitrine's looks stand on, so neither look installs (SGNativeUI, SGRedesignedUI) and the
// Redesigned UI switch reads off. What does not draw on Spotify's screens runs as usual.
BOOL SGSpotifyLooksUnavailable(void);
void SGSetEnabled(NSString *key, BOOL on);

// A setting picked from a list, stored as the index into it; the choice rows of
// Settings/SGModPage.h write these.
NSInteger SGInt(NSString *key, NSInteger fallback);
void SGSetInt(NSString *key, NSInteger value);

// What -stringForKey: answers (a string as it is, a number as its stringValue, else nil), kept like the switches.
// A writer of such a key calls SGPrefsChanged() after its write, as SGSetInt does.
NSString *SGString(NSString *key);
// What -arrayForKey: answers (an array as it is, else nil), kept like the switches; same rule for its writers.
NSArray *SGArray(NSString *key);

// The accessors keep what they read until the defaults change. An observer of NSUserDefaultsDidChangeNotification
// that reads them calls this first, as observers are not called in a set order.
void SGPrefsChanged(void);
// Runs `write`, whose defaults writes go to keys the accessors never read (a counter, the last track), without
// dropping what they keep: the change notification such a write posts, on this thread before it returns, is
// passed over, as is any SGPrefsChanged() made inside. Nothing in `write` may change a key the accessors read.
void SGPrefsWriteUnmemoized(void (^write)(void));

// Overrides of Spotify's remote-config flags, stored under SGFlagOverridePrefix + flag key;
// nil keeps Spotify's value. Shared/Flags reads them, the All flags page and flag rows write them.
extern NSString *const SGFlagOverridePrefix;
id SGFlagOverride(NSString *key);
void SGSetFlagOverride(NSString *key, id value);

// Moves a stored setting to another key, once: nothing happens unless `from` is set and `to` is not.
// A feature that leaves Redesigned/ for Shared/ loses the ".redesign." from its keys this way, so the
// switch someone already flipped is still the one they get.
void SGMigrateKey(NSString *from, NSString *to);

// Quits Spotify so the hooks read the switches afresh on the next launch; the writes reach cfprefsd first.
void SGRestartSpotify(void);

// Apple Music's red, 0xRRGGBB, offered under either look's accent color.
#define SGAppleMusicRed 0xFA2D48
// Spotify's own green, the token either look's accent replaces.
#define SGSpotifyGreen 0x1ED760
