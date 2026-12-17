"""Compare configured equipment with historical listings. Never changes live loot."""
import json
from pathlib import Path


HERE = Path(__file__).resolve().parent
DATA = HERE.parents[1] / "data"


def load(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def audit():
    tables = {}
    for path in (DATA / "lootTables" / "dungeons").rglob("*.json"):
        table = load(path)
        key = table["lootTable"]
        if key in tables:
            raise ValueError(f"Duplicate loot table {key}")
        tables[key] = {item["id"] for pool in table["pools"] if pool["enabled"]
                       for item in pool["items"] if item["weight"] and item["quantity"]["max"]}

    for duty, reference in load(HERE / "chestReferences.json").items():
        route = load(DATA / "encounterTimelines" / "dungeons" / duty / "route.json")
        for chest in route["treasure"]:
            encounter = chest["encounter"]
            source = reference["encounters"][encounter]
            reported = set(reference["reportedItems"][source])
            configured = tables[chest["table"]]
            yield {"duty": duty, "encounter": encounter, "table": chest["table"],
                   "unconfirmed": sorted(configured - reported),
                   "absent": sorted(reported - configured)}


if __name__ == "__main__":
    print(json.dumps(list(audit()), indent=2))
