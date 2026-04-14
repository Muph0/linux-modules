#!/bin/bash
# Run this from your module directory

# 1. Find rust-project.json
JSON_FILE="./rust-project.json"

if [ ! -f "$JSON_FILE" ]; then
    echo "Error: Cannot find $JSON_FILE"
    exit 1
fi

RUST_ROOT=kmodule.rs
if [ ! -f "$RUST_ROOT" ]; then
    echo "Error: Cannot find $RUST_ROOT"
    exit 1
fi


# 2. Extract the name from the module! macro in kmodule.rs
MOD_NAME=$(grep -Pzo 'module!\s*\{(.|\n)*?name:\s*"\K[^"]+' "$RUST_ROOT" | tr -d '\0')

if [ -z "$MOD_NAME" ]; then
    echo "Error: Could not extract module name from $RUST_ROOT"
    exit 1
fi

# 3. Get absolute path of current kmodule.rs
ABS_PATH=$(realpath ./kmodule.rs)

# 4. Find core/kernel indices and append the new crate
jq --arg name "$MOD_NAME" \
   --arg path "$ABS_PATH" \
   '(.crates | map(.display_name == "core") | index(true)) as $core |
    (.crates | map(.display_name == "kernel") | index(true)) as $kernel |
    .crates += [{
        display_name: $name,
        root_module: $path,
        edition: "2021",
        deps: [
            { crate: $core, name: "core" },
            { crate: $kernel, name: "kernel" }
        ],
        env: {
            "RUST_MODFILE": $name
        },
        is_workspace_member: true,
	is_procmacro: false
    }]' "$JSON_FILE" > "$JSON_FILE.tmp" && mv "$JSON_FILE.tmp" "$JSON_FILE"

echo "✅ Patched $MOD_NAME into $JSON_FILE"
