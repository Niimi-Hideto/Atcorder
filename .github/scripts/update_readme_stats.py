"""README.md の成績欄（マーカーで囲んだ区間）と AC ヒートマップを最新にする。

- レート・最高レート・参加回数：AtCoder 公式のコンテスト成績 JSON
- AC 数・ヒートマップ：AtCoder Problems（kenkoooo.com）の提出一覧
- 問題記号ごとの数：このリポジトリ内の .cpp ファイル（ユニークな問題数）

README は数値が変わったときだけ書き換える（更新日も変わったときだけ進む）。
ヒートマップの SVG（明暗2枚）は AC か週が変わったときだけ中身が変わるように作る。
標準ライブラリのみで動く。リポジトリのルートで実行する。
"""

import gzip
import json
import re
import sys
import time
import urllib.request
from collections import Counter
from datetime import date, datetime, timedelta, timezone
from pathlib import Path

USER = "nim16"
README = Path("README.md")
HEATMAPS = {t: Path(f"stats/ac-heatmap-{t}.svg") for t in ("light", "dark")}
START = "<!-- ATCODER-STATS:START -->"
END = "<!-- ATCODER-STATS:END -->"
HEADERS = {
    "User-Agent": "atcoder-readme-stats (GitHub Actions, once a day)",
    "Accept-Encoding": "gzip",
}
JST = timezone(timedelta(hours=9))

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


def fetch_submissions():
    """AtCoder Problems の提出一覧を全件取る（1回500件まで。間隔を空けて続きを取る）。"""
    subs, from_second = [], 0
    while True:
        page = fetch_json(
            "https://kenkoooo.com/atcoder/atcoder-api/v3/user/submissions"
            f"?user={USER}&from_second={from_second}"
        )
        subs += page
        if len(page) < 500:
            return subs
        from_second = page[-1]["epoch_second"] + 1
        time.sleep(2)


def first_ac_dates(subs) -> dict:
    """問題ごとに、初めて AC した日（日本時間）を返す。"""
    first = {}
    for s in sorted(subs, key=lambda s: s["epoch_second"]):
        if s["result"] == "AC" and s["problem_id"] not in first:
            first[s["problem_id"]] = datetime.fromtimestamp(s["epoch_second"], JST).date()
    return first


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


# ---------------------------------------------------------------- ヒートマップ

CELL, GAP = 11, 2
STEP = CELL + GAP
WEEKS = 53
LEFT, TOP = 30, 46
# 1日に初ACした問題数 → 色の段階（0〜4）
LEVELS = [(7, 4), (4, 3), (2, 2), (1, 1)]
# GitHub のテーマごとの配色（README では <picture> で出し分ける）
THEMES = {
    "light": {"text": "#57606a", "title": "#1f2328",
              "levels": ["#ebedf0", "#9be9a8", "#40c463", "#30a14e", "#216e39"]},
    "dark": {"text": "#8b949e", "title": "#e6edf3",
             "levels": ["#2d333b", "#0e4429", "#006d32", "#26a641", "#39d353"]},
}


def level_of(n: int) -> int:
    for low, lv in LEVELS:
        if n >= low:
            return lv
    return 0


def streaks(days: set, today: date):
    """(現在の連続日数, 最長の連続日数)。今日まだ解いていなければ昨日までで数える。"""
    cur, d = 0, today if today in days else today - timedelta(days=1)
    while d in days:
        cur += 1
        d -= timedelta(days=1)
    best = run = 0
    prev = None
    for d in sorted(days):
        run = run + 1 if prev and d - prev == timedelta(days=1) else 1
        best = max(best, run)
        prev = d
    return cur, best


def build_heatmap(first: dict, today: date, theme: str) -> str:
    pal = THEMES[theme]
    per_day = Counter(first.values())
    # 列＝週（日曜はじまり）。今週の土曜までを描き、未来の日も空マスで置く
    # （日付が進むだけでは SVG が変わらないようにするため）
    end = today + timedelta(days=(5 - today.weekday()) % 7)
    start = end - timedelta(days=WEEKS * 7 - 1)
    in_range = sum(n for d, n in per_day.items() if start <= d <= today)
    cur, best = streaks(set(per_day), today)

    width = LEFT + WEEKS * STEP + 8
    height = TOP + 7 * STEP + 30
    out = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
        f'viewBox="0 0 {width} {height}" role="img" aria-label="AtCoder AC heatmap">',
        "<style>",
        "text{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI','Hiragino Sans','Noto Sans JP',sans-serif;"
        f"fill:{pal['text']};font-size:10px}}",
        f".t{{font-size:13px;font-weight:600;fill:{pal['title']}}}.s{{font-size:11px}}",
        "".join(f".l{i}{{fill:{c}}}" for i, c in enumerate(pal["levels"])),
        "</style>",
        f'<text class="t" x="0" y="15">AtCoder 精進ヒートマップ</text>',
        f'<text class="s" x="{width - 8}" y="15" text-anchor="end">'
        f"直近1年 {in_range}問 ・ 連続 {cur}日（最長 {best}日）</text>",
    ]

    # 月ラベル：その月の1日を含む週の列に置く（前のラベルと近すぎたら省く）
    last_col = -10
    for w in range(WEEKS):
        week_start = start + timedelta(days=w * 7)
        firsts = [week_start + timedelta(days=i) for i in range(7)]
        month_first = next((d for d in firsts if d.day == 1), None)
        if w == 0 and month_first is None and week_start.day <= 21:
            month_first = week_start
        if month_first and w - last_col >= 3:
            out.append(f'<text x="{LEFT + w * STEP}" y="{TOP - 6}">{month_first.month}月</text>')
            last_col = w

    for row, label in ((1, "月"), (3, "水"), (5, "金")):
        out.append(f'<text x="0" y="{TOP + row * STEP + 9}">{label}</text>')

    for w in range(WEEKS):
        for r in range(7):
            d = start + timedelta(days=w * 7 + r)
            lv = level_of(per_day.get(d, 0)) if d <= today else 0
            out.append(
                f'<rect class="l{lv}" x="{LEFT + w * STEP}" y="{TOP + r * STEP}" '
                f'width="{CELL}" height="{CELL}" rx="2"/>'
            )

    # 凡例
    ly = TOP + 7 * STEP + 12
    lx = width - 8 - 5 * STEP - 24
    out.append(f'<text x="{lx - 6}" y="{ly + 9}" text-anchor="end">少</text>')
    for lv in range(5):
        out.append(
            f'<rect class="l{lv}" x="{lx + lv * STEP}" y="{ly}" width="{CELL}" height="{CELL}" rx="2"/>'
        )
    out.append(f'<text x="{lx + 5 * STEP + 4}" y="{ly + 9}">多</text>')
    out.append(f'<text x="0" y="{ly + 9}">1マス＝1日（日本時間）に初めてACした問題数</text>')
    out.append("</svg>")
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------- README

def build_block(updated: str, ac: int) -> str:
    history = fetch_json(f"https://atcoder.jp/users/{USER}/history/json")
    rated = [h for h in history if h.get("IsRated")]
    if not rated:
        raise RuntimeError("レーティング対象のコンテスト履歴が取得できませんでした")
    rating = rated[-1]["NewRating"]
    highest = max(h["NewRating"] for h in rated)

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
        "<picture>",
        f'  <source media="(prefers-color-scheme: dark)" srcset="{HEATMAPS["dark"].as_posix()}">',
        f'  <img alt="AtCoder 精進ヒートマップ" src="{HEATMAPS["light"].as_posix()}">',
        "</picture>",
        "",
        "このリポジトリで管理している問題数（書き直しは1問として数える）",
        "",
        "| A | B | C | D | E | 鉄則本 |",
        "|:---:|:---:|:---:|:---:|:---:|:---:|",
        "| " + " | ".join(str(abc[c]) for c in "ABCDE") + f" | {tessoku} |",
        "",
        f"<sub>{updated} 更新｜GitHub Actions で毎日自動更新。AC数とヒートマップは [AtCoder Problems](https://kenkoooo.com/atcoder/#/user/{USER}) の提出データから集計</sub>",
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

    today = datetime.now(JST).date()
    first = first_ac_dates(fetch_submissions())

    for theme, path in HEATMAPS.items():
        path.parent.mkdir(exist_ok=True)
        path.write_text(build_heatmap(first, today, theme), encoding="utf-8")

    new_block = build_block(today.isoformat(), len(first))
    head, rest = text.split(START, 1)
    old_block, tail = rest.split(END, 1)
    old_block = START + old_block + END

    if strip_date(old_block) == strip_date(new_block):
        print("README は変化なし")
        return 0

    README.write_text(head + new_block + tail, encoding="utf-8")
    print("README.md を更新しました")
    print(new_block)
    return 0


if __name__ == "__main__":
    sys.exit(main())
