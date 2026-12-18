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
        actual = {chest.get("encounter") for chest in route["treasure"] if not chest.get("availableOnEntry")}
        if actual != set(reference["encounters"]):
            raise ValueError(f"Encounter coffer coverage changed for {duty}")
        for chest in route["treasure"]:
            if chest.get("availableOnEntry"):
                direct = "directItem" in chest
                if ("encounter" in chest or direct == ("table" in chest)
                        or not (chest["directItem"] > 0 if direct else tables[chest["table"]])):
                    raise ValueError(f"Invalid side coffer in {duty}")
                continue
            encounter = chest["encounter"]
            source = reference["encounters"][encounter]
            reported = set(reference["reportedItems"][source])
            configured = tables[chest["table"]]
            yield {"duty": duty, "encounter": encounter, "table": chest["table"],
                   "unconfirmed": sorted(configured - reported),
                   "absent": sorted(reported - configured)}


if __name__ == "__main__":
    results = list(audit())
    differences = [row for row in results if row["unconfirmed"] or row["absent"]]
    if differences:
        print(json.dumps(differences, indent=2))
        raise SystemExit(1)
    print(f"Checked {len(results)} encounter coffers against the item references.")
