import json

from card import Input, Output
from tsugumi import Markdown, Table, send


def run(inputs: Input) -> Output:
    directory = inputs.require("report").open()
    regions = json.loads((directory / "summary.json").read_text())["regions"]
    send(Table(["Region", "Units", "Revenue"], [[r["region"], r["units"], r["revenue"]] for r in regions]))
    send(Markdown((directory / "report.md").read_text()))
    return Output()
