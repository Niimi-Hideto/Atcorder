"""README.md の成績欄（マーカーで囲んだ区間）と AC ヒートマップを最新にする。

- レート・最高レート・参加回数・レート推移：AtCoder 公式のコンテスト成績 JSON
- AC 数・ヒートマップ：AtCoder Problems（kenkoooo.com）の提出一覧

直前の土曜までの提出データがまだそろっていなければ、何も書き換えずに終わる。
定期実行では、その週のヒートマップが更新済みのときも何もしない（月曜・火曜は予備の実行）。
README は数値が変わったときだけ書き換える（更新日も変わったときだけ進む）。
レート推移の SVG はコンテストのたび、ヒートマップの SVG は週が変わったときだけ中身が変わるように作る。
標準ライブラリのみで動く。リポジトリのルートで実行する。
"""

import gzip
import json
import os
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
RATING_CHARTS = {t: Path(f"stats/rating-{t}.svg") for t in ("light", "dark")}
CARDS = {t: Path(f"stats/card-{t}.svg") for t in ("light", "dark")}
CUMULATIVE = {t: Path(f"stats/cumulative-{t}.svg") for t in ("light", "dark")}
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


# 累積グラフの分類（下から積む順）
CATEGORIES = ["ABC A", "ABC B", "ABC C", "ABC D〜", "鉄則本", "その他"]


def category_of(problem_id: str, contest_id: str) -> str:
    m = re.fullmatch(r"abc\d+_([a-h])", problem_id)
    if contest_id.startswith("abc") and m:
        return {"a": "ABC A", "b": "ABC B", "c": "ABC C"}.get(m.group(1), "ABC D〜")
    if contest_id == "tessoku-book":
        return "鉄則本"
    return "その他"


def last_saturday(today: date) -> date:
    """直前に終わった週（日曜はじまり）の最終日。今日が土曜なら1週間前の土曜。"""
    return today - timedelta(days=(today.weekday() + 2) % 7 or 7)


def data_is_ready(week_end: date) -> bool:
    """AtCoder Problems の収集が week_end の終わりまで進んだか。

    自分が提出していない日と収集の遅れを区別するため、全ユーザーの提出で判断する。
    """
    next_day = datetime.combine(week_end + timedelta(days=1), datetime.min.time(), JST)
    return bool(fetch_json(
        f"https://kenkoooo.com/atcoder/atcoder-api/v3/from/{int(next_day.timestamp())}"
    ))


def first_acs(subs) -> dict:
    """問題ごとに (初めて AC した日（日本時間）, 分類) を返す。"""
    first = {}
    for s in sorted(subs, key=lambda s: s["epoch_second"]):
        if s["result"] == "AC" and s["problem_id"] not in first:
            first[s["problem_id"]] = (
                datetime.fromtimestamp(s["epoch_second"], JST).date(),
                category_of(s["problem_id"], s["contest_id"]),
            )
    return first


def color_of(rating: int):
    for i, (low, name, emoji) in enumerate(COLORS):
        if rating >= low:
            nxt = COLORS[i - 1] if i > 0 else None
            return name, emoji, nxt
    raise ValueError(rating)


# ---------------------------------------------------------------- ヒートマップ

CELL, GAP = 11, 2
STEP = CELL + GAP
WEEKS = 53
LEFT, TOP = 30, 46
# 1日の提出数 → 色の段階（0〜4）
LEVELS = [(11, 4), (6, 3), (3, 2), (1, 1)]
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


def build_heatmap(subs: list, today: date, theme: str) -> str:
    pal = THEMES[theme]
    # AC 以外や解き直しも含めて、その日に提出した数を数える
    per_day = Counter(datetime.fromtimestamp(s["epoch_second"], JST).date() for s in subs)
    # 列＝週（日曜はじまり）。終わった週だけを描く（右端＝直前の土曜までの1週間）。
    # 日曜に更新するので、始まったばかりの週を出すとほぼ空の列が1週間残ってしまう。
    # 提出数と連続日数も、表示に合わせてその土曜までで数える
    end = last_saturday(today)
    start = end - timedelta(days=WEEKS * 7 - 1)
    per_day = Counter({d: n for d, n in per_day.items() if d <= end})
    in_range = sum(n for d, n in per_day.items() if d >= start)
    cur, best = streaks(set(per_day), end + timedelta(days=1))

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
        f'<text class="s" x="0" y="15">直近1年 {in_range}提出 ・ 連続 {cur}日（最長 {best}日）</text>',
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
            lv = level_of(per_day.get(d, 0))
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
    out.append(f'<text x="0" y="{ly + 9}">1マス＝1日（日本時間）の提出数</text>')
    out.append("</svg>")
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------- レート推移

# 色帯（下限, AtCoder の色）
BANDS = [
    (0, "#808080"), (400, "#804000"), (800, "#008000"), (1200, "#00C0C0"),
    (1600, "#0000FF"), (2000, "#C0C000"), (2400, "#FF8000"), (2800, "#FF0000"),
]
CHART_THEMES = {
    "light": {"text": "#57606a", "title": "#1f2328", "line": "#57606a",
              "grid": "#d0d7de", "band": 0.16, "ring": "#ffffff"},
    "dark": {"text": "#8b949e", "title": "#e6edf3", "line": "#8b949e",
             "grid": "#30363d", "band": 0.28, "ring": "#0d1117"},
}


def band_color(rating: int) -> str:
    return [c for low, c in BANDS if rating >= low][-1]


def build_rating_chart(rated: list, theme: str) -> str:
    pal = CHART_THEMES[theme]
    points = [(datetime.fromisoformat(h["EndTime"]).date(), h["NewRating"]) for h in rated]
    highest = max(r for _, r in points)

    # 縦軸：0 から「最高レートの次の色の境界 + 100」まで（次の色の帯が見えるように）
    next_border = next((low for low, _ in BANDS if low > highest), highest + 400)
    y_max = next_border + 100

    # 横長だと傾きがつぶれるので、ほかの画像（幅 727）の 75% の幅にする
    width, height = 545, 320
    left, right, top, bottom = 38, 14, 14, 24
    plot_w, plot_h = width - left - right, height - top - bottom
    d0, d1 = points[0][0], points[-1][0]
    span = max((d1 - d0).days, 1)
    pad = 24  # 最初と最後のコンテストの外側に空ける幅

    def x(d: date) -> float:
        if len(points) == 1:
            return left + plot_w / 2
        return left + pad + (plot_w - 2 * pad) * (d - d0).days / span

    def y(r: float) -> float:
        return top + plot_h * (1 - r / y_max)

    out = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
        f'viewBox="0 0 {width} {height}" role="img" aria-label="AtCoder rating history">',
        "<style>",
        "text{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI','Hiragino Sans','Noto Sans JP',sans-serif;"
        f"fill:{pal['text']};font-size:10px}}",
        f".t{{font-size:13px;font-weight:600;fill:{pal['title']}}}.s{{font-size:11px}}",
        "</style>",
    ]

    # 色帯
    for i, (low, color) in enumerate(BANDS):
        if low >= y_max:
            break
        high = min(BANDS[i + 1][0] if i + 1 < len(BANDS) else y_max, y_max)
        out.append(
            f'<rect x="{left}" y="{y(high):.1f}" width="{plot_w}" height="{y(low) - y(high):.1f}" '
            f'fill="{color}" fill-opacity="{pal["band"]}"/>'
        )

    # 目盛り（200 ごと）
    for r in range(0, y_max + 1, 200):
        out.append(f'<text x="{left - 6}" y="{y(r) + 3.5:.1f}" text-anchor="end">{r}</text>')

    # 月ラベル：各月の1日の位置（グラフの左にはみ出すときは左端）
    months, m = [], date(d0.year, d0.month, 1)
    while m <= d1:
        months.append(m)
        m = date(m.year + (m.month == 12), m.month % 12 + 1, 1)
    last_x = -100.0
    for m in months:
        mx = max(x(m), left)
        if mx - last_x >= 40:
            out.append(f'<text x="{mx:.1f}" y="{height - 6}" text-anchor="middle">{m.month}月</text>')
            out.append(
                f'<line x1="{mx:.1f}" y1="{top}" x2="{mx:.1f}" y2="{top + plot_h}" '
                f'stroke="{pal["grid"]}" stroke-dasharray="2 3"/>'
            )
            last_x = mx

    # 折れ線と点（点はそのときのレートの色）
    path = " ".join(f"{x(d):.1f},{y(r):.1f}" for d, r in points)
    out.append(f'<polyline points="{path}" fill="none" stroke="{pal["line"]}" stroke-width="1.5"/>')
    for d, r in points:
        out.append(
            f'<circle cx="{x(d):.1f}" cy="{y(r):.1f}" r="3.5" fill="{band_color(r)}" '
            f'stroke="{pal["ring"]}" stroke-width="1"/>'
        )

    # 最高レートの点に値を付ける（AtCoder のグラフと同じ。今のレートはカードに出ている）。
    # 同じ値が何度かあれば一番新しい点。両隣はそれ以下なので、真上に置けば線と重ならない
    # 近くに似た高さの点があってもどれを指すかわかるよう、点を輪で囲み、文字から線を下ろす
    hd, hr = max(points, key=lambda p: (p[1], p[0]))
    hx, hy = x(hd), y(hr)
    out += [
        f'<circle cx="{hx:.1f}" cy="{hy:.1f}" r="7" fill="none" stroke="{pal["title"]}" stroke-width="1.5"/>',
        f'<line x1="{hx:.1f}" y1="{hy - 7:.1f}" x2="{hx:.1f}" y2="{hy - 17:.1f}" stroke="{pal["title"]}" stroke-width="1"/>',
        f'<text class="s" x="{hx:.1f}" y="{hy - 21:.1f}" text-anchor="middle">'
        f'最高 <tspan font-weight="600" fill="{pal["title"]}">{hr}</tspan></text>',
    ]
    out.append("</svg>")
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------- 成績カード

# 暗い背景で文字として読めるよう、ダーク用は明るめにした色
DARK_TEXT = {
    "#808080": "#a8a8a8", "#804000": "#d08a4c", "#008000": "#3fb950", "#00C0C0": "#39c5cf",
    "#0000FF": "#7b9bff", "#C0C000": "#d9c84a", "#FF8000": "#ff9a3c", "#FF0000": "#ff6b6b",
}
CARD_THEMES = {
    "light": {"text": "#57606a", "title": "#1f2328", "track": "#ebedf0"},
    "dark": {"text": "#8b949e", "title": "#e6edf3", "track": "#2d333b"},
}


def build_card(rated: list, ac: int, theme: str) -> str:
    pal = CARD_THEMES[theme]
    rating = rated[-1]["NewRating"]
    highest = max(h["NewRating"] for h in rated)
    name, _, nxt = color_of(rating)
    low = [lo for lo, _ in BANDS if rating >= lo][-1]

    def tint(c: str) -> str:
        return DARK_TEXT[c] if theme == "dark" else c

    color = tint(band_color(rating))
    width, height = 727, 118
    bar_y, bar_h = 82, 10

    out = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
        f'viewBox="0 0 {width} {height}" role="img" aria-label="AtCoder rating card">',
        "<style>",
        "text{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI','Hiragino Sans','Noto Sans JP',sans-serif;"
        f"fill:{pal['text']};font-size:11px}}",
        f".t{{font-size:13px;font-weight:600;fill:{pal['title']}}}",
        f".r{{font-size:42px;font-weight:700;fill:{color}}}",
        f".c{{font-size:15px;font-weight:600;fill:{color}}}",
        ".m{font-size:12px}",
        "</style>",
        f'<text class="t" x="0" y="15">AtCoder {USER}</text>',
        f'<text class="m" x="{width}" y="15" text-anchor="end">'
        f"{len(rated)}回参加 ・ {ac} AC</text>",
        f'<text class="r" x="0" y="66">{rating}</text>',
        f'<text class="c" x="{len(str(rating)) * 27 + 6}" y="66">{name}</text>',
        f'<rect x="0" y="{bar_y}" width="{width}" height="{bar_h}" rx="5" fill="{pal["track"]}"/>',
    ]
    if nxt:
        high, next_name, next_color = nxt[0], nxt[1], tint(band_color(nxt[0]))
        ratio = (rating - low) / (high - low)
        # 最高レートから下がっている分を薄く見せる（上の色まで行っていたら右端まで）
        peak = (min(highest, high) - low) / (high - low)
        if highest > rating:
            out.append(
                f'<rect x="0" y="{bar_y}" width="{width * peak:.1f}" height="{bar_h}" rx="5" '
                f'fill="{color}" fill-opacity="0.35"/>'
            )
        out += [
            f'<rect x="0" y="{bar_y}" width="{width * ratio:.1f}" height="{bar_h}" rx="5" fill="{color}"/>',
            f'<text class="m" x="{width}" y="66" text-anchor="end">'
            f'<tspan fill="{next_color}" font-weight="600">{next_name}</tspan>まであと '
            f'<tspan font-weight="600" fill="{pal["title"]}">{high - rating}</tspan></text>',
            f'<text x="0" y="{bar_y + bar_h + 16}">{low}</text>',
            f'<text x="{width}" y="{bar_y + bar_h + 16}" text-anchor="end">{high}</text>',
            # 最高レートはバーの該当位置の真下に置く（両端の目盛りとは重ねない）
            f'<text x="{min(max(width * peak, 55), width - 55):.1f}" y="{bar_y + bar_h + 16}" '
            f'text-anchor="middle">最高 <tspan font-weight="600" fill="{pal["title"]}">{highest}</tspan></text>',
        ]
    else:
        out.append(f'<rect x="0" y="{bar_y}" width="{width}" height="{bar_h}" rx="5" fill="{color}"/>')
        out.append(f'<text x="{width}" y="{bar_y + bar_h + 16}" text-anchor="end">最高 {highest}</text>')
    out.append("</svg>")
    return "\n".join(out) + "\n"


def picture(paths: dict, alt: str, width: str = "100%") -> list:
    """GitHub のテーマに合わせてライト／ダークの画像を出し分ける。"""
    return [
        "<picture>",
        f'  <source media="(prefers-color-scheme: dark)" srcset="{paths["dark"].as_posix()}">',
        f'  <img alt="{alt}" src="{paths["light"].as_posix()}" width="{width}">',
        "</picture>",
    ]


# ---------------------------------------------------------------- 累積AC

STACK_THEMES = {
    "light": {"text": "#57606a", "grid": "#d0d7de",
              "colors": ["#b6d4ee", "#7fb2e0", "#3f86c9", "#1f4e8c", "#f0a35e", "#c4c9cf"]},
    "dark": {"text": "#8b949e", "grid": "#30363d",
             "colors": ["#2b4a6e", "#3d6fa6", "#5b9be0", "#a3cdfa", "#d18a45", "#545d68"]},
}


def build_cumulative(first: dict, theme: str) -> str:
    """初めて AC した問題数の累積を、分類ごとに積み上げた面グラフ。"""
    pal = STACK_THEMES[theme]
    per_day = {c: Counter() for c in CATEGORIES}
    for d, cat in first.values():
        per_day[cat][d] += 1
    totals = {c: sum(per_day[c].values()) for c in CATEGORIES}
    d0 = min(d for d, _ in first.values())
    d1 = max(d for d, _ in first.values())
    days = [d0 + timedelta(days=i) for i in range((d1 - d0).days + 1)]

    # 日ごとの累積（分類ごと）
    cum, run = [], {c: 0 for c in CATEGORIES}
    for d in days:
        for c in CATEGORIES:
            run[c] += per_day[c][d]
        cum.append(dict(run))
    total = sum(totals.values())
    step = next(st for st in (50, 100, 200, 500, 1000, 2000) if total / st <= 5)
    y_max = -(-total // step) * step

    width, height = 727, 220
    left, right, top, bottom = 38, 14, 34, 24
    plot_w, plot_h = width - left - right, height - top - bottom
    span = max(len(days) - 1, 1)

    def x(i: int) -> float:
        return left + plot_w * i / span

    def y(v: float) -> float:
        return top + plot_h * (1 - v / y_max)

    out = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
        f'viewBox="0 0 {width} {height}" role="img" aria-label="AtCoder cumulative AC">',
        "<style>",
        "text{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI','Hiragino Sans','Noto Sans JP',sans-serif;"
        f"fill:{pal['text']};font-size:10px}}",
        ".s{font-size:11px}",
        "</style>",
    ]

    # 凡例（分類と問題数）
    lx = 0
    for c, color in zip(CATEGORIES, pal["colors"]):
        label = f"{c} {totals[c]}"
        out.append(f'<rect x="{lx}" y="6" width="10" height="10" rx="2" fill="{color}"/>')
        out.append(f'<text class="s" x="{lx + 14}" y="15">{label}</text>')
        # 整数だけで計算する（Python のバージョンで小数の誤差が変わり、SVG が揺れないように）
        lx += 14 + sum(11 if ord(ch) > 0x2000 else 6 for ch in label) + 18
    out.append(f'<text class="s" x="{width - right}" y="15" text-anchor="end">合計 {total}問</text>')

    # 目盛り
    for v in range(0, y_max + 1, step):
        out.append(f'<text x="{left - 6}" y="{y(v) + 3.5:.1f}" text-anchor="end">{v}</text>')
        out.append(
            f'<line x1="{left}" y1="{y(v):.1f}" x2="{left + plot_w}" y2="{y(v):.1f}" '
            f'stroke="{pal["grid"]}" stroke-dasharray="2 3"/>'
        )

    # 月ラベル
    last_x, m = -100.0, date(d0.year, d0.month, 1)
    while m <= d1:
        mx = x((max(m, d0) - d0).days)
        if mx - last_x >= 40:
            out.append(f'<text x="{mx:.1f}" y="{height - 6}" text-anchor="middle">{m.month}月</text>')
            last_x = mx
        m = date(m.year + (m.month == 12), m.month % 12 + 1, 1)

    # 積み上げ面
    base = [0] * len(days)
    for c, color in zip(CATEGORIES, pal["colors"]):
        upper = [base[i] + cum[i][c] for i in range(len(days))]
        if totals[c]:
            pts = [f"{x(i):.1f},{y(v):.1f}" for i, v in enumerate(upper)]
            pts += [f"{x(i):.1f},{y(base[i]):.1f}" for i in reversed(range(len(days)))]
            out.append(f'<polygon points="{" ".join(pts)}" fill="{color}"/>')
        base = upper
    out.append("</svg>")
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------- README

def build_block(updated: str) -> str:
    lines = [
        START,
        f'<a href="https://atcoder.jp/users/{USER}">',
        *picture(CARDS, f"AtCoder {USER} のレート"),
        "</a>",
        "",
        "## レート推移",
        "",
        '<p align="center">',
        *picture(RATING_CHARTS, "AtCoder レート推移", "75%"),
        "</p>",
        "",
        "## 精進",
        "",
        *picture(CUMULATIVE, "初めてACした問題数の累積"),
        "",
        *picture(HEATMAPS, "AtCoder 精進ヒートマップ"),
        "",
        f"<sub>GitHub Actions で毎週日曜に自動更新（{updated} 更新）。"
        f"AC数と精進のグラフは [AtCoder Problems](https://kenkoooo.com/atcoder/#/user/{USER}) の提出データから集計</sub>",
        END,
    ]
    return "\n".join(lines)


def strip_date(text: str) -> str:
    return re.sub(r"（\d{4}-\d{2}-\d{2} 更新）", "（DATE 更新）", text)


def main() -> int:
    text = README.read_text(encoding="utf-8")
    if START not in text or END not in text:
        print(f"README.md に {START} / {END} が見つかりません", file=sys.stderr)
        return 1

    today = datetime.now(JST).date()
    week_end = last_saturday(today)
    if not data_is_ready(week_end):
        print(f"提出データが {week_end}（土）までそろっていないため、更新を見送りました")
        return 0
    time.sleep(2)

    subs = fetch_submissions()
    if os.environ.get("GITHUB_EVENT_NAME") == "schedule" and all(
        path.exists() and path.read_text(encoding="utf-8") == build_heatmap(subs, today, theme)
        for theme, path in HEATMAPS.items()
    ):
        print(f"{week_end}（土）までの週は更新済みです")
        return 0

    first = first_acs(subs)
    history = fetch_json(f"https://atcoder.jp/users/{USER}/history/json")
    rated = [h for h in history if h.get("IsRated")]
    if not rated or not first:
        raise RuntimeError("コンテスト履歴または提出データが取得できませんでした")

    outputs = [
        (HEATMAPS, lambda t: build_heatmap(subs, today, t)),
        (CUMULATIVE, lambda t: build_cumulative(first, t)),
        (RATING_CHARTS, lambda t: build_rating_chart(rated, t)),
        (CARDS, lambda t: build_card(rated, len(first), t)),
    ]
    images_changed = False
    for paths, build in outputs:
        for theme, path in paths.items():
            svg = build(theme)
            if not path.exists() or path.read_text(encoding="utf-8") != svg:
                images_changed = True
                path.parent.mkdir(exist_ok=True)
                path.write_text(svg, encoding="utf-8")

    new_block = build_block(today.isoformat())
    head, rest = text.split(START, 1)
    old_block, tail = rest.split(END, 1)
    old_block = START + old_block + END

    # 画像だけ変わったときも更新日を進める
    if not images_changed and strip_date(old_block) == strip_date(new_block):
        print("変化なし")
        return 0

    README.write_text(head + new_block + tail, encoding="utf-8")
    print("README.md を更新しました")
    return 0


if __name__ == "__main__":
    sys.exit(main())
