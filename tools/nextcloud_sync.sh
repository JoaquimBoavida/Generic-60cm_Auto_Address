#!/bin/sh
# Copia o projecto (ficheiros do git) para a pasta de trabalho na Nextcloud:
#   C:\Users\Joaquim Boavida\Nextcloud\Multidigital\Trabalho_JB\Bombas\Firmware_STM32\60CM
# Por WebDAV; a credencial (app password) vem do ambiente da sessao Claude Code.
# Uso (na raiz do repositorio): sh tools/nextcloud_sync.sh
set -e
B="https://cloud.multidigital.com/remote.php/webdav/Multidigital/Trabalho_JB/Bombas/Firmware_STM32/60CM"
cd "$(dirname "$0")/.."
git ls-files | grep -v '^\.gitignore$' | while read -r f; do
  d=$(dirname "$f"); p=""
  [ "$d" = "." ] || for parte in $(echo "$d" | tr '/' ' '); do   # pastas intermedias tambem
    p="${p:+$p/}$parte"
    curl -sS -o /dev/null -X MKCOL "$B/$p"
  done
  c=$(curl -sS -o /dev/null -w "%{http_code}" -T "$f" "$B/$f")
  case "$c" in 201|204) echo "ok  $f" ;; *) echo "ERRO $c $f"; exit 1 ;; esac
done
