#!/usr/bin/env bash
# Compile, installe et lance Chromium B.S.U. sur Sailfish OS.
set -euo pipefail
cd "$(dirname "$0")"

if [[ -z ${PHONE:-} && -r .phone ]]; then
    PHONE=$(head -n 1 .phone)
fi
: "${PHONE:?Définir PHONE ou écrire l’adresse du téléphone dans .phone}"

# La cible ARM64 est configurée localement dans .sfdk/target.
sfdk build
rpm=
for file in RPMS/chromium-bsu-[0-9]*.aarch64.rpm; do
    if [[ -f $file && ( -z $rpm || $file -nt $rpm ) ]]; then
        rpm=$file
    fi
done
: "${rpm:?Aucun RPM ARM64 de Chromium B.S.U. dans RPMS/}"

echo "Transfert de $rpm"
scp "$rpm" "root@$PHONE:/root/chromium-bsu.rpm"
ssh "root@$PHONE" 'set -e
    if pidof chromium-bsu >/dev/null; then
        killall chromium-bsu
        sleep 1
        killall -9 chromium-bsu 2>/dev/null || true
    fi
    pkcon -y install-local /root/chromium-bsu.rpm
    rpm -q chromium-bsu
'
ssh "defaultuser@$PHONE" 'set -e
    gio launch /usr/share/applications/chromium-bsu.desktop </dev/null >/dev/null 2>&1
    sleep 4
    pidof chromium-bsu >/dev/null || { echo "Chromium B.S.U. ne tourne pas après le lancement." >&2; exit 1; }
'
echo "Chromium B.S.U. lancé sur $PHONE"
