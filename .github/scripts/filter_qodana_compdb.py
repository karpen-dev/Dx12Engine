import json
from pathlib import Path


database = Path("build/compile_commands.json")
filtered_database = Path("build/qodana_compile_commands.json")
commands = json.loads(database.read_text(encoding="utf-8"))


def is_third_party(command):
    source_path = command["file"].replace("\\", "/").lower()
    return "/libs/" in f"/{source_path.lstrip('/')}"


filtered_commands = [command for command in commands if not is_third_party(command)]

if not filtered_commands:
    raise RuntimeError("Filtering removed every compile command; refusing to run Qodana.")

filtered_database.write_text(
    json.dumps(filtered_commands, indent=2) + "\n",
    encoding="utf-8",
)
print(f"Qodana compile commands: retained {len(filtered_commands)} of {len(commands)}")
