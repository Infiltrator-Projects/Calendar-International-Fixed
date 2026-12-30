> Historical notes for the previous implementation at `05beb55bbf8b`. See the [current packaging](../README.md#packaging).

# International Fixed Calendar packaging

Version: `VERSION`. Package: `infiltrator-calendar-international-fixed`.

`make release` creates two uploaded assets: a portable amd64 Debian package and a small text-only native network installer (`-native-installer.run`). GitHub supplies its automatic source ZIP separately. The installer fetches the exact provider revision and its pinned Common submodule, verifies their identities, builds locally and installs a native package; it embeds neither source archives nor binary payloads.

The aggressive installer compiles twice with GCC: instrumentation and actual provider-ABI training, then `-O3`, the compiler's local CPU target, LTO and measured PGO. Missing profile data is a build failure. Copy-regression and model-accuracy checks run during training, on the final build and after stripping. Floating-point semantics are preserved; no fast-math flag is used. Calendar authority comparison remains a separate forensic audit because some published authorities intentionally disagree.

The native package has version `VERSION+native1`; the generic release uses `VERSION`. Both own only `/System/Resources/Calendars/International Fixed Calendar.so` and passive documentation under `/System/Resources/Documentation/Calendar-International-Fixed.pdf`. No installer scripts, training code or source archive are installed. Debian package metadata records source revision, flags, PGO, package identity and the installed module's SHA-256. Runtime dependencies include the actual minimum GLIBC symbol version, GLib where needed, and an ICU 72–81 alternative for ICU-backed formatting.

`Replaces: infiltrator-calendar-resources` permits dpkg to transfer this provider's existing path from the old combined package without deleting the other providers. Removing this package removes its own module; removing a consumer does not. Reinstalling the legacy combined package is not the independent upgrade path; InfiltratorOS now installs the independent providers. Common's source implementation is preserved.

The release workflow installs and tests the exact native `.run` on Ubuntu 24.04, qualifies the two uploaded artifacts, stages a draft release, verifies every remotely uploaded byte, and publishes that draft. Published releases are immutable; product changes require advancing `VERSION`. A rerun for a superseded main commit does not publish.

Translations use the provider-owned gettext domain `infiltrator-calendar-international-fixed`. The package ships only its own messages in `/usr/share/locale/<language>/LC_MESSAGES/infiltrator-calendar-international-fixed.mo`; Common’s combined translation package is not required. The exact compiled catalogues are checked through the provider ABI before packaging.
