#!/bin/bash
# release_gitee.sh <tag> <asset-file> [release-name]
#
# Publish a firmware asset as a Gitee release.
#
#   scripts/release_gitee.sh v2.5.0 releases/v2.5.0_m5stack-tab5.zip
#   scripts/release_gitee.sh v2.5.1 releases/v2.5.1.zip "v2.5.1 - Tab5"
#
# The tag is created at HEAD and pushed before the release is created, so the
# release always points at a commit that already exists on the remote.
#
# Authentication: an access token with the `projects` scope is read from the
# macOS keychain. Store it once with:
#
#   security add-generic-password -s gitee-api -a "$GITEE_OWNER" -U -w <token>
#
# Override via environment: GITEE_OWNER, GITEE_REPO, GITEE_TOKEN,
# GITEE_KEYCHAIN_SERVICE, GITEE_KEYCHAIN_ACCOUNT.

set -euo pipefail

OWNER="${GITEE_OWNER:-DLGGmakerDIY}"
REPO="${GITEE_REPO:-xiaozhi-tab5}"
KEYCHAIN_SERVICE="${GITEE_KEYCHAIN_SERVICE:-gitee-api}"
KEYCHAIN_ACCOUNT="${GITEE_KEYCHAIN_ACCOUNT:-$OWNER}"
API="https://gitee.com/api/v5/repos/$OWNER/$REPO"
WEB="https://gitee.com/$OWNER/$REPO"

die() {
    echo "error: $*" >&2
    exit 1
}

usage() {
    sed -n '2,/^$/p' "$0" | sed 's/^# \{0,1\}//'
    exit 1
}

# jsonq <python-expression>  -- reads JSON on stdin, prints the result
jsonq() {
    python3 -c 'import json,sys;d=json.load(sys.stdin);print(eval(sys.argv[1]))' "$1"
}

[ $# -ge 2 ] && [ $# -le 3 ] || usage

TAG="$1"
ASSET="$2"
NAME="${3:-$TAG}"

case "$TAG" in
v*) ;;
*) die "tag must start with 'v' (got '$TAG')" ;;
esac

[ -f "$ASSET" ] || die "asset not found: $ASSET"
command -v curl >/dev/null || die "curl is required"
command -v python3 >/dev/null || die "python3 is required"

cd "$(git rev-parse --show-toplevel)"

TOKEN="${GITEE_TOKEN:-}"
if [ -z "$TOKEN" ]; then
    command -v security >/dev/null ||
        die "no token: set GITEE_TOKEN or store one in the macOS keychain"
    TOKEN="$(security find-generic-password -s "$KEYCHAIN_SERVICE" \
        -a "$KEYCHAIN_ACCOUNT" -w 2>/dev/null)" ||
        die "no token in keychain ($KEYCHAIN_SERVICE/$KEYCHAIN_ACCOUNT).
       Store one with:
         security add-generic-password -s $KEYCHAIN_SERVICE -a $KEYCHAIN_ACCOUNT -U -w <token>"
fi

api() {
    curl -sS -H "Authorization: token $TOKEN" "$@"
}

# Fail early on a bad token instead of after the tag is already pushed.
[ -n "$(api "$API" | jsonq 'd.get("path","")')" ] ||
    die "token rejected by gitee.com ($OWNER)"

git rev-parse -q --verify "refs/tags/$TAG" >/dev/null &&
    die "tag $TAG already exists locally"
git ls-remote --exit-code --tags origin "refs/tags/$TAG" >/dev/null 2>&1 &&
    die "tag $TAG already exists on origin"

[ -z "$(git status --porcelain)" ] ||
    die "worktree is dirty; commit or stash before releasing"

echo "==> creating and pushing tag $TAG at $(git rev-parse --short HEAD)"
git tag -a "$TAG" -m "$NAME"
git push origin "refs/tags/$TAG"

BODY_FILE="$(mktemp)"
trap 'rm -f "$BODY_FILE"' EXIT
cat >"$BODY_FILE" <<EOF
## $NAME

| 文件 | 说明 |
| --- | --- |
| \`$(basename "$ASSET")\` | $(du -h "$ASSET" | cut -f1) |

SHA256: \`$(shasum -a 256 "$ASSET" | cut -d' ' -f1)\`

EOF

echo "==> creating release $TAG"
RELEASE_ID="$(curl -sS -H "Authorization: token $TOKEN" -X POST "$API/releases" \
    -F "tag_name=$TAG" \
    -F "name=$NAME" \
    -F "target_commitish=$TAG" \
    -F "body@$BODY_FILE" \
    -F "prerelease=false" | jsonq 'd["id"]')" ||
    die "release creation failed for $TAG"

echo "==> uploading $(basename "$ASSET")"
curl -sS -H "Authorization: token $TOKEN" -X POST \
    "$API/releases/$RELEASE_ID/attach_files" \
    -F "file=@$ASSET" | jsonq 'd["browser_download_url"]' >/dev/null ||
    die "upload failed for $ASSET"

echo
echo "released $TAG"
echo "  page:     $WEB/releases/tag/$TAG"
echo "  download: $WEB/releases/download/$TAG/$(basename "$ASSET")"
