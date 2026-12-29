#!/usr/bin/env bash
# Backup and rollback helper for the isolated staging tree only.
# Production is never modified by these operations.
set -euo pipefail
STAGE_ROOT="${STAGE_ROOT:-/opt/parazit-staging-4.1.0}"
BACKUP_DIR="${BACKUP_DIR:-/opt/parazit-staging-4.1.0/backup}"
case "${1:-}" in
  backup)
    install -d -m 0700 "$BACKUP_DIR"
    STAMP="$(date -u +%Y%m%dT%H%M%SZ)"
    tar -C "$STAGE_ROOT" --exclude='./backup' -czf "$BACKUP_DIR/staging-$STAMP.tar.gz" .
    sha256sum "$BACKUP_DIR/staging-$STAMP.tar.gz" > "$BACKUP_DIR/staging-$STAMP.tar.gz.sha256"
    echo "Staging backup created and hashed in $BACKUP_DIR"
    ;;
  rollback)
    SNAP="${2:?Usage: backup-rollback.sh rollback <backup.tar.gz>}"
    sha256sum -c "${SNAP}.sha256"
    echo "Stopping only staging processes (never production etlded in /home/etserver or /srv)."
    pkill -f "$STAGE_ROOT/server/etlded" 2>/dev/null || true
    tar -C "$STAGE_ROOT" -xzf "$SNAP"
    echo "Staging rollback complete from $SNAP"
    ;;
  *)
    echo "Usage: $0 backup | rollback <backup.tar.gz>"; exit 2;;
esac
