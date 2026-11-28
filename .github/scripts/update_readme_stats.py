"""README.md の成績欄（マーカーで囲んだ区間）を最新の値に書き換える。

- レート・最高レート・参加回数：AtCoder 公式のコンテスト成績 JSON
- AC 数：AtCoder Problems（kenkoooo.com）の API
- 問題記号ごとの数：このリポジトリ内の .cpp ファイル（ユニークな問題数）

数値が変わったときだけ README を書き換える（更新日も変わったときだけ進む）。
標準ライブラリのみで動く。リポジトリのルートで実行する。
"""

import gzip
import json
import re
import sys
import urllib.request
from datetime import datetime, timedelta, timezone
from pathlib import Path

USER = "nim16"
README = Path("README.md")
START = "<!-- ATCODER-STATS:START -->"
END = "<!-- ATCODER-STATS:END -->"
HEADERS = {
    "User-Agent": "atcoder-readme-stats (GitHub Actions, once a day)",
    "Accept-Encoding": "gzip",
}

# (下限, 色名, 絵文字)
COLORS = [
    (2800, "赤", "🔴"),
    (2400, "橙", "🟠"),
    (2000, "黄", "🟡"),
    (1600, "青", "🔵"),
    (1200, "水", "🩵"),
    (800, "緑", "🟢"),
    (400, "茶", "🟤"),
    (0, "灰", "⚪"),
]


def fetch_json(url: str):
    req = urllib.request.Request(url, headers=HEADERS)
    with urllib.request.urlopen(req, timeout=30) as res:
        body = res.read()
        if res.headers.get("Content-Encoding") == "gzip":
            body = gzip.decompress(body)
    return json.loads(body)


def color_of(rating: int):
    for i, (low, name, emoji) in enumerate(COLORS):
        if rating >= low:
            nxt = COLORS[i - 1] if i > 0 else None
            return name, emoji, nxt
    raise ValueError(rating)


def count_unique(folder: str, pattern: str) -> int:
    """folder 以下の .cpp から pattern に合う問題IDを数える（_2 などの書き直しは1問扱い）。"""
    regex = re.compile(pattern)
    ids = set()
    for path in Path(folder).rglob("*.cpp"):
        m = regex.fullmatch(path.name)
        if m:
            ids.add(m.group(1))
    return len(ids)


def build_block(updated: str) -> str:
    history = fetch_json(f"https://atcoder.jp/users/{USER}/history/json")
    rated = [h for h in history if h.get("IsRated")]
    if not rated:
        raise RuntimeError("レーティング対象のコンテスト履歴が取得できませんでした")
    rating = rated[-1]["NewRating"]
    highest = max(h["NewRating"] for h in rated)

    ac = fetch_json(
        f"https://kenkoooo.com/atcoder/atcoder-api/v3/user/ac_rank?user={USER}"
    )["count"]

    name, emoji, nxt = color_of(rating)
    to_next = f"{nxt[2]}{nxt[1]}まであと **{nxt[0] - rating}**" if nxt else "—"

    # ABC_X/ は「X + 3桁」（例：A460.cpp, C449_2.cpp）。X1.cpp のような作業用ファイルは数えない
    abc = {c: count_unique(f"ABC_{c}", rf"({c}\d{{3}})(?:_.*)?\.cpp") for c in "ABCDE"}
    tessoku = count_unique("競技プログラミングの鉄則", r"([A-C]\d{2})(?:_.*)?\.cpp")

    lines = [
        START,
        f"[![AtCoder](https://img.shields.io/badge/AtCoder-{USER}-black)](https://atcoder.jp/users/{USER})",
        "",
        "| 色 | レート | 最高 | 次の色 | 参加 | AC数 |",
        "|:---:|:---:|:---:|:---:|:---:|:---:|",
        f"| {emoji}{name} | **{rating}** | {highest} | {to_next} | {len(rated)}回 | {ac}問 |",
        "",
        "このリポジトリで管理している問題数（書き直しは1問として数える）",
        "",
        "| A | B | C | D | E | 鉄則本 |",
        "|:---:|:---:|:---:|:---:|:---:|:---:|",
        "| " + " | ".join(str(abc[c]) for c in "ABCDE") + f" | {tessoku} |",
        "",
        f"<sub>{updated} 更新｜GitHub Actions で毎日自動更新。AC数は [AtCoder Problems](https://kenkoooo.com/atcoder/#/user/{USER}) の値</sub>",
        END,
    ]
    return "\n".join(lines)


def strip_date(block: str) -> str:
    return re.sub(r"<sub>\d{4}-\d{2}-\d{2} 更新", "<sub>DATE 更新", block)


def main() -> int:
    text = README.read_text(encoding="utf-8")
    if START not in text or END not in text:
        print(f"README.md に {START} / {END} が見つかりません", file=sys.stderr)
        return 1

    today = datetime.now(timezone(timedelta(hours=9))).strftime("%Y-%m-%d")
    new_block = build_block(today)

    head, rest = text.split(START, 1)
    old_block, tail = rest.split(END, 1)
    old_block = START + old_block + END

    if strip_date(old_block) == strip_date(new_block):
        print("変化なし")
        return 0

    README.write_text(head + new_block + tail, encoding="utf-8")
    print("README.md を更新しました")
    print(new_block)
    return 0


if __name__ == "__main__":
    sys.exit(main())
