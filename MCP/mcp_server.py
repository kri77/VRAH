# VRAH - Villa Rolands Automatisk Historieforteller
# Copyright (c) 2025 Kjetil Ringstad
# MIT License — see LICENSE file
import httpx
from mcp.server import Server
from mcp.server.stdio import stdio_server
from mcp import types

API = "http://localhost:8000"
app = Server("story-machine")

def call_api(endpoint: str, data: dict) -> str:
    try:
        r = httpx.post(f"{API}/{endpoint}", json=data, timeout=10)
        return r.json().get("response", "OK")
    except Exception as e:
        return f"Error: {e}"

# =====================
# TOOLS
# =====================
@app.list_tools()
async def list_tools() -> list[types.Tool]:
    return [
        types.Tool(
            name="trigger_scene",
            description="Trigger an atmospheric scene on the hardware. Use during storytelling to add physical effects.",
            inputSchema={
                "type": "object",
                "properties": {
                    "name": {
                        "type": "string",
                        "enum": ["THUNDER","FIRE","SPOOKY","JUMP",
                                 "CREAK","HEART","NIGHT","WIND","CALM", "CHASE","OFF"],
                        "description": "Scene to trigger"
                    }
                },
                "required": ["name"]
            }
        ),
        types.Tool(
            name="set_led",
            description="Control an individual LED. Use to set atmosphere during the story.",
            inputSchema={
                "type": "object",
                "properties": {
                    "color": {
                        "type": "string",
                        "enum": ["R","Y","B","G","W","ALL"],
                        "description": "R=red Y=yellow B=blue G=green W=white ALL=all"
                    },
                    "value": {
                        "type": "integer",
                        "minimum": 0,
                        "maximum": 255,
                        "description": "0=off, 1=full on, 2-255=brightness level"
                    }
                },
                "required": ["color", "value"]
            }
        ),
        types.Tool(
            name="move_servo",
            description="Move the story puppet servo to an angle.",
            inputSchema={
                "type": "object",
                "properties": {
                    "angle": {
                        "type": "integer",
                        "minimum": 0,
                        "maximum": 180,
                        "description": "0=left, 90=center, 180=right"
                    },
                    "slow": {
                        "type": "boolean",
                        "description": "True for slow creep, False for instant movement"
                    }
                },
                "required": ["angle"]
            }
        ),
        types.Tool(
            name="play_tone",
            description="Play a tone on the passive buzzer.",
            inputSchema={
                "type": "object",
                "properties": {
                    "frequency": {
                        "type": "integer",
                        "description": "Frequency in Hz. Low=80 eerie=200 musical=440"
                    },
                    "duration_ms": {
                        "type": "integer",
                        "description": "Duration in milliseconds"
                    }
                },
                "required": ["frequency", "duration_ms"]
            }
        ),
        types.Tool(
            name="hardware_status",
            description="Check if the Arduino is connected.",
            inputSchema={
                "type": "object",
                "properties": {}
            }
        )
    ]

# =====================
# TOOL HANDLERS
# =====================
@app.call_tool()
async def call_tool(name: str, arguments: dict) -> list[types.TextContent]:

    if name == "trigger_scene":
        result = call_api("scene", {"name": arguments["name"]})

    elif name == "set_led":
        result = call_api("led", {
            "color": arguments["color"],
            "value": arguments["value"]
        })

    elif name == "move_servo":
        result = call_api("servo", {
            "angle": arguments["angle"],
            "slow": arguments.get("slow", False)
        })

    elif name == "play_tone":
        result = call_api("tone", {
            "frequency": arguments["frequency"],
            "duration_ms": arguments["duration_ms"]
        })

    elif name == "hardware_status":
        try:
            r = httpx.get(f"{API}/status", timeout=5)
            result = str(r.json())
        except Exception as e:
            result = f"Error: {e}"

    else:
        result = f"Unknown tool: {name}"

    return [types.TextContent(type="text", text=result)]

# =====================
# RUN
# =====================
async def main():
    async with stdio_server() as (read, write):
        await app.run(read, write, app.create_initialization_options())

if __name__ == "__main__":
    import asyncio
    asyncio.run(main())