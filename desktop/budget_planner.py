"""Native Tk budget-allocation planner for the Pytyliki Workbench.

The planner is a local scenario calculator. It does not fetch prices, read
financial accounts, persist spending history or submit transactions.
"""
from __future__ import annotations

import tkinter as tk
from tkinter import ttk
from typing import Mapping


CAP = 500
STEP = 10

CATEGORIES = (
    ("groceries_core", "Продукты", "Крупы, хлеб, яйца, овощи и белковые продукты", 280),
    ("transit_pool", "Транспорт", "Проездной баланс и резерв поездок", 120),
    ("caffeine_ping", "Кофе и перекус", "Небольшая необязательная покупка", 50),
    ("household_health", "Быт и первая помощь", "Гигиена, расходники и базовая аптечка", 0),
    ("knowledge_or_leisure", "Обучение и досуг", "Книга, учебный материал или отдых", 0),
    ("spare_buffer", "Резерв", "Незапланированные расходы и разница цен", 50),
)

PRESETS: dict[str, tuple[int, ...]] = {
    "balanced": (280, 120, 50, 0, 0, 50),
    "survival_batch": (370, 50, 0, 30, 0, 50),
    "transit_buffer": (260, 160, 0, 30, 0, 50),
    "context_reset": (250, 80, 70, 50, 0, 50),
    "tech_debt_cleanup": (260, 80, 0, 110, 0, 50),
    "knowledge_upgrade": (260, 80, 0, 30, 80, 50),
}

PRESET_LABELS = {
    "balanced": "Сбалансированный",
    "survival_batch": "Базовые продукты",
    "transit_buffer": "Транспортный резерв",
    "context_reset": "Перезагрузка контекста",
    "tech_debt_cleanup": "Бытовые расходники",
    "knowledge_upgrade": "Знания и досуг",
}


def calculate_totals(values: Mapping[str, int], cap: int = CAP) -> dict[str, int | bool]:
    """Calculate a budget without mutating caller-owned values."""
    if isinstance(cap, bool) or not isinstance(cap, int) or cap < 0:
        raise ValueError("Budget cap must be a non-negative integer.")

    expected = {item[0] for item in CATEGORIES}
    if set(values) != expected:
        missing = sorted(expected.difference(values))
        extra = sorted(set(values).difference(expected))
        raise ValueError(f"Invalid budget categories; missing={missing}, extra={extra}")

    total = 0
    for key, amount in values.items():
        if isinstance(amount, bool) or not isinstance(amount, int) or amount < 0:
            raise ValueError(f"{key} must be a non-negative integer.")
        if amount % STEP:
            raise ValueError(f"{key} must use {STEP} UAH increments.")
        total += amount

    remaining = cap - total
    return {
        "cap": cap,
        "total": total,
        "remaining": max(0, remaining),
        "overage": max(0, -remaining),
        "within_budget": remaining >= 0,
    }


class BudgetPlannerWindow(tk.Toplevel):
    """Native six-category planning dialog embedded in the Workbench."""

    def __init__(self, parent: tk.Misc) -> None:
        super().__init__(parent)
        self.title("Pytyliki · Budget Planner")
        self.transient(parent)
        self.minsize(760, 520)
        self.geometry("940x680")
        self.configure(background="#040404")

        self._palette = getattr(parent, "_palette", {})
        self._surface = self._palette.get("surface", "#13505B")
        self._raised = self._palette.get("raised", "#0D353D")
        self._text = self._palette.get("text", "#D7D9CE")
        self._muted = self._palette.get("muted", "#AEB7AD")
        self._accent = self._palette.get("accent", "#119DA4")
        self._warning = self._palette.get("warning", "#F0BE64")

        self._values = {key: default for key, _name, _hint, default in CATEGORIES}
        self._variables: dict[str, tk.IntVar] = {}
        self._amount_labels: dict[str, ttk.Label] = {}
        self._bars: dict[str, ttk.Progressbar] = {}

        style = ttk.Style(self)
        style.configure("Budget.TFrame", background=self._surface)
        style.configure("Budget.Card.TFrame", background=self._raised, padding=12)
        style.configure("Budget.TLabel", background=self._surface, foreground=self._text)
        style.configure("Budget.Muted.TLabel", background=self._surface, foreground=self._muted)
        style.configure("Budget.Accent.TLabel", background=self._surface, foreground=self._accent)
        style.configure("Budget.Value.TLabel", background=self._raised, foreground=self._text,
                        font=("Segoe UI Semibold", 13))
        style.configure("Budget.Horizontal.TProgressbar", troughcolor="#06191D",
                        background=self._accent, bordercolor=self._surface,
                        lightcolor=self._accent, darkcolor=self._accent)

        shell = ttk.Frame(self, style="Budget.TFrame", padding=18)
        shell.pack(fill="both", expand=True)

        header = ttk.Frame(shell, style="Budget.TFrame")
        header.pack(fill="x", pady=(0, 14))
        title_block = ttk.Frame(header, style="Budget.TFrame")
        title_block.pack(side="left", fill="x", expand=True)
        ttk.Label(title_block, text="LOCAL RESOURCE ALLOCATION",
                  style="Budget.Accent.TLabel").pack(anchor="w")
        ttk.Label(title_block, text="Распределение 500 грн",
                  style="Budget.TLabel", font=("Segoe UI Semibold", 22)).pack(anchor="w", pady=(4, 2))
        ttk.Label(title_block,
                  text="Сценарная модель без подключения к банкам и без актуальных цен.",
                  style="Budget.Muted.TLabel").pack(anchor="w")
        cap_box = ttk.Frame(header, style="Budget.Card.TFrame")
        cap_box.pack(side="right", padx=(14, 0))
        ttk.Label(cap_box, text="BUDGET CAP", style="Budget.Muted.TLabel").pack(anchor="w")
        ttk.Label(cap_box, text=f"{CAP} UAH", style="Budget.Value.TLabel").pack(anchor="w")

        summary = ttk.Frame(shell, style="Budget.TFrame")
        summary.pack(fill="x", pady=(0, 14))
        self.total_var = tk.StringVar()
        self.remaining_label_var = tk.StringVar(value="Остаток")
        self.remaining_var = tk.StringVar()
        self.percent_var = tk.StringVar()
        for column in range(3):
            summary.columnconfigure(column, weight=1)
        self._summary_card(summary, 0, "РАСПРЕДЕЛЕНО", self.total_var)
        self._summary_card(summary, 1, self.remaining_label_var, self.remaining_var)
        self._summary_card(summary, 2, "ИСПОЛЬЗОВАНИЕ", self.percent_var)

        preset_row = ttk.Frame(shell, style="Budget.TFrame")
        preset_row.pack(fill="x", pady=(0, 12))
        ttk.Label(preset_row, text="Сценарий", style="Budget.TLabel").pack(side="left", padx=(0, 8))
        self.preset_var = tk.StringVar(value="balanced")
        self.preset_box = ttk.Combobox(
            preset_row, textvariable=self.preset_var, state="readonly", width=26,
            values=tuple(PRESET_LABELS),
        )
        self.preset_box.configure(postcommand=self._refresh_preset_labels)
        self.preset_box.pack(side="left")
        self.preset_box.bind("<<ComboboxSelected>>", self._on_preset)
        ttk.Button(preset_row, text="Сбросить", command=self.reset).pack(side="right")

        self.cards = ttk.Frame(shell, style="Budget.TFrame")
        self.cards.pack(fill="both", expand=True)
        for column in range(2):
            self.cards.columnconfigure(column, weight=1)
        for index, (key, name, hint, _default) in enumerate(CATEGORIES):
            self._build_category_card(index, key, name, hint)

        footer = ttk.Frame(shell, style="Budget.TFrame")
        footer.pack(fill="x", pady=(14, 0))
        self.status_var = tk.StringVar()
        self.status_label = ttk.Label(footer, textvariable=self.status_var,
                                      style="Budget.Accent.TLabel")
        self.status_label.pack(side="left", fill="x", expand=True)
        ttk.Button(footer, text="Закрыть", command=self.destroy).pack(side="right")

        self._refresh_preset_labels()
        self._render()

    def _summary_card(self, parent: ttk.Frame, column: int, title: str,
                      variable: tk.StringVar) -> None:
        card = ttk.Frame(parent, style="Budget.Card.TFrame")
        card.grid(row=0, column=column, sticky="ew", padx=(0 if column == 0 else 6, 0))
        ttk.Label(card, text=title, style="Budget.Muted.TLabel").pack(anchor="w")
        ttk.Label(card, textvariable=variable, style="Budget.Value.TLabel").pack(anchor="w", pady=(4, 0))

    def _refresh_preset_labels(self) -> None:
        self.preset_box.configure(values=tuple(PRESET_LABELS.values()))

    def _build_category_card(self, index: int, key: str, name: str, hint: str) -> None:
        card = ttk.Frame(self.cards, style="Budget.Card.TFrame")
        row, column = divmod(index, 2)
        card.grid(row=row, column=column, sticky="nsew",
                  padx=(0 if column == 0 else 6, 0),
                  pady=(0, 6))
        top = ttk.Frame(card, style="Budget.Card.TFrame")
        top.pack(fill="x")
        ttk.Label(top, text=name, style="Budget.TLabel",
                  font=("Segoe UI Semibold", 11)).pack(side="left")
        amount = ttk.Label(top, text="", style="Budget.Value.TLabel")
        amount.pack(side="right")
        self._amount_labels[key] = amount
        ttk.Label(card, text=hint, style="Budget.Muted.TLabel",
                  wraplength=370).pack(anchor="w", pady=(3, 8))
        variable = tk.IntVar(value=self._values[key])
        self._variables[key] = variable
        scale = tk.Scale(
            card, from_=0, to=CAP, resolution=STEP, orient="horizontal",
            showvalue=False, variable=variable, command=lambda _value, k=key: self._on_slider(k),
            background=self._raised, foreground=self._text, troughcolor="#06191D",
            activebackground=self._accent, highlightthickness=0, borderwidth=0,
            sliderrelief="flat", length=340,
        )
        scale.pack(fill="x")
        bar = ttk.Progressbar(card, maximum=CAP, style="Budget.Horizontal.TProgressbar")
        bar.pack(fill="x", pady=(6, 0))
        self._bars[key] = bar

    def _on_slider(self, key: str) -> None:
        self._values[key] = int(self._variables[key].get())
        self.preset_var.set("Пользовательский")
        self._render()

    def _on_preset(self, _event: object = None) -> None:
        selected_label = self.preset_var.get()
        key = next((key for key, label in PRESET_LABELS.items() if label == selected_label), None)
        if key is None:
            return
        for (category, *_), amount in zip(CATEGORIES, PRESETS[key], strict=True):
            self._values[category] = amount
            self._variables[category].set(amount)
        self._render()

    def reset(self) -> None:
        self.preset_var.set(PRESET_LABELS["balanced"])
        self._on_preset()

    def _render(self) -> None:
        totals = calculate_totals(self._values)
        self.total_var.set(f"{totals['total']} грн")
        if totals["within_budget"]:
            self.remaining_label_var.set("Остаток")
            self.remaining_var.set(f"{totals['remaining']} грн")
            self.status_var.set(
                "Лимит распределён полностью." if totals["remaining"] == 0
                else f"В пределах лимита. Не распределено: {totals['remaining']} грн."
            )
        else:
            self.remaining_label_var.set("Превышение")
            self.remaining_var.set(f"{totals['overage']} грн")
            self.status_var.set(f"Превышение на {totals['overage']} грн. Уменьшите категории.")
        self.percent_var.set(f"{round(totals['total'] / CAP * 100)}%")
        for key, _name, _hint, _default in CATEGORIES:
            value = self._values[key]
            self._amount_labels[key].configure(text=f"{value} грн")
            self._bars[key].configure(value=min(value, CAP))


__all__ = [
    "BudgetPlannerWindow", "CAP", "CATEGORIES", "PRESETS",
    "PRESET_LABELS", "calculate_totals",
]
