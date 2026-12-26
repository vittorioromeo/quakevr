"""ab_numbers.py -- what quest_ab.py and pc_ab.py share: the numbers of the runs of two builds taken in turns, their table, and
the verdict against the port's bar (DESIGN.md section 10: no scene slower at p50 or p99 by more than 5% and 0.05 ms).

numbers[scene][metric][name] = one figure a run, in the order the runs were made (their n-th runs belong together: the pair
was made side by side, on the same warm machine); None: that run gave none. A figure that is missing is never a pass."""
import statistics

BAR_SHARE, BAR_MS = 0.05, 0.05
JUDGED = ("GPU p50", "GPU p99", "CPU p50", "CPU p99", "frame p50", "frame p99")


def there(figures):
    return [x for x in figures if x is not None]


def turns(names, runs):
    """The names in turns, each other pair the other way round: a drift of the machine (heat, charge) falls on both."""
    out = []
    for k in range(runs):
        out += [(k + 1, n) for n in (names if k % 2 == 0 else list(reversed(names)))]
    return out


def differences(per_name, a, b):
    """b - a, run by run."""
    return [y - x for x, y in zip(per_name.get(a, []), per_name.get(b, [])) if x is not None and y is not None]


def noise_of(numbers, a, b):
    """noise[scene][metric]: the largest difference of a run's pair, of one build against itself (a twin run)."""
    return {s: {m: max((abs(d) for d in differences(v, a, b)), default=0.0) for m, v in ms.items()} for s, ms in numbers.items()}


def lacking(numbers, names, scenes, metrics, runs):
    """What the verdict needs and a run didn't give: "hub GPU p50 of vk (2 of 3 runs)"."""
    out = []
    for s in scenes:
        for m in metrics:
            for n in names:
                have = len(there(numbers.get(s, {}).get(m, {}).get(n, [])))
                if have < max(runs, 1):
                    out.append(f"{s} {m} of {n} ({have} of {runs} runs)")
    return out


def table(numbers, names, noise=None):
    """The table as Markdown lines, and the scenes and metrics over the bar. One name: its figures alone."""
    a, b = names[0], names[1] if len(names) > 1 else None
    head = f"| scene | figure | {a} (median of its runs; lowest..highest) |"
    head += f" {b} | {b} - {a} | runs' own differences | noise |" if b else ""
    lines, over = [head, "|" + "---|" * (head.count("|") - 1)], []
    for scene, metrics in numbers.items():
        for metric, per in metrics.items():
            x, y = there(per.get(a, [])), there(per.get(b, [])) if b else []
            row = f"| {scene} | {metric} | " + (f"{statistics.median(x):.2f} ({min(x):.2f}..{max(x):.2f}) |" if x else "**missing** |")
            if x and y:
                mx, my, each = statistics.median(x), statistics.median(y), differences(per, a, b)
                d, n = my - mx, (noise or {}).get(scene, {}).get(metric)
                bad = metric in JUDGED and d > BAR_MS and d > BAR_SHARE * mx
                if bad:
                    over.append((scene, metric, d, n))
                row += (f" {my:.2f} ({min(y):.2f}..{max(y):.2f}) | {d:+.2f} ({100 * d / mx if mx else 0:+.1f}%){' **slower**' if bad else ''} |"
                        f" {' '.join(f'{e:+.2f}' for e in each)} | {'' if n is None else f'{n:.2f}'} |")
            elif b:
                row += (f" {statistics.median(y):.2f} ({min(y):.2f}..{max(y):.2f})" if y else " **missing**") + " | - | - | - |"
            lines.append(row)
    return lines, over


def bar_line(over, runs, asked, lacks=()):
    """One line: whether the bar holds. lacks: lacking()'s, or whatever else forbids a verdict."""
    slower = "; ".join(f"{s} {m} {d:+.2f} ms" + (" (within the twin runs' noise)" if n is not None and d <= n else "") for s, m, d, n in over)
    if runs < asked or lacks:
        return (f"NOT COMPLETE: {runs} of {asked} runs" + (f"; {'; '.join(lacks)}" if lacks else "") +
                (f". Over the bar so far: {slower}" if slower else ""))
    if not over:
        return "WITHIN THE BAR (no scene slower at p50 or p99 by more than 5% and 0.05 ms)"
    return "OVER THE BAR: " + slower
