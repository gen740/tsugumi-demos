from card import Input, Output
from tsugumi import Markdown, send


def run(inputs: Input) -> Output:
    summary = inputs.require("summary")
    send(Markdown(f"**{summary.detections}** detections out of **{summary.comparisons}** comparisons."))
    return Output()
