Name: chromium-bsu
Version: 0.9.16.1
Release: 7
License: Artistic-Clarified and MIT
Summary: Chromium B.S.U. for Sailfish OS
BuildRequires: cmake
BuildRequires: pkgconfig(sdl2)
BuildRequires: pkgconfig(gio-2.0)
BuildRequires: pkgconfig(libpng)
BuildRequires: pkgconfig(freetype2)
BuildRequires: pkgconfig(fontconfig)
BuildRequires: desktop-file-utils
%description
Two-button SDL2 port. Includes graphics, sound effects and music.
%prep
%build
cmake -S gl4es -B build -DNOX11=ON -DNO_INIT_CONSTRUCTOR=ON -DSTATICLIB=ON -DCMAKE_C_FLAGS="-DDEFAULT_ES=2 -fcommon"
make -C build -j6
make -j6
%install
install -d %{buildroot}/usr/share/chromium-bsu/png %{buildroot}/usr/share/chromium-bsu/wav
install -m644 data/png/*.png %{buildroot}/usr/share/chromium-bsu/png/
install -m644 data/wav/*.wav %{buildroot}/usr/share/chromium-bsu/wav/
install -Dm755 chromium-bsu %{buildroot}/usr/bin/chromium-bsu
install -Dm644 chromium-bsu.desktop %{buildroot}/usr/share/applications/chromium-bsu.desktop
for n in 86 108 128 172; do
 install -Dm644 icons/$n.png %{buildroot}/usr/share/icons/hicolor/${n}x${n}/apps/chromium-bsu.png
done
%files
%license COPYING gl4es/LICENSE data/wav/license.txt
/usr/share/chromium-bsu
/usr/bin/chromium-bsu
/usr/share/applications/chromium-bsu.desktop
/usr/share/icons/hicolor/*/apps/chromium-bsu.png
