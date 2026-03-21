#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import json
import re
import sys
import urllib.request
from typing import Any, Dict

import re


LLAMA_URL = "http://127.0.0.1:8080/v1/completions"

_BANNED_DIR_WORDS = [
    "上面","下面","前面","后面","左边","右边","旁边","附近",
    "上","下","前","后","左","右","里","外"
]

_PLACE_NON_SENSE_PREFIX = re.compile(
    r"^(我的|你(的)?|你的|他(的)?|他的|她(的)?|她的|它(的)?|它的|"
    r"我们(的)?|你们(的)?|他们(的)?|她们(的)?|咱们(的)?|"
    r"别人(的)?|他人(的)?|某人(的)?|"
    r"这个|那个|这些|那些|这(个)?|那(个)?)"
)

# 你要的固定 schema（最终我们会强制整理成这三个字段）
ALLOWED_ACTIONS = {"fetch", "go", "inspect", "place"}


def build_prompt(user_text: str) -> str:
    schema = r'{"action":"fetch|go|inspect|place|chat","first_place_query":"string","second_place_query":"string","object_query":"string"}'
    return (
        "你是机器人任务语义解析器，只输出一行严格JSON，不要<think>，不要解释，不要额外键。\n"
        f"输出格式必须完全一致：{schema}\n"
        "动作定义：\n"
        "- fetch：去某地拿/取/抓/带回某物\n"
        "- go：仅移动到地点\n"
        "- inspect：去某地查看/检查/找一下（面向场景或物体）\n"
        "- place：把某物放到某地\n"
        "- chat：非机器人动作请求（闲聊/问答/时间/天气/解释/计算/知识问答/系统状态等），此时三个字段必须都为空字符串。\n"
        "\n"
        "地点抽取规则：\n"
        "- first_place_query：一级地点（房间/区域），如：客厅/餐厅/厨房/卧室/走廊/书房/玄关。\n"
        "- second_place_query：二级地点名词（必须是“承载物/家具/台面/放置点/区域”，不是目标物体），如：桌子/餐桌/茶几/书桌/书架/柜子/抽屉/床/沙发/门口。\n"
        "  - 严格限制：second_place_query 只能是固定环境中的家具/承载物/台面/区域；绝对禁止填入可被拿取的目标物体（如：杯子/雨伞/本子/笔/钥匙/手机/充电器/衣服）。\n"
        "  - 如果句子中没有出现明确的承载物/家具/台面（例如只有“去书房拿本子/拿笔”），则 second_place_query 必须输出空字符串 \"\"。\n"
        "  - second_place_query 必须去掉方位词：上/下/左/右/前/后/里/外/旁边/附近/上面/下面/前面/后面/左边/右边。\n"
        "  - 例如“客厅的桌子上”应输出 first_place_query=客厅，second_place_query=桌子（不要‘上’）。\n"
        "\n"
        "object_query 抽取规则（非常重要，必须严格遵守）：\n"
        "- object_query 只能包含【视觉/几何可直接判别】的修饰词 + 物体名词本体。\n"
        "- 必须删除任何【非视觉可判别】以及数量的修饰或前缀，它们绝对禁止出现在 object_query 中，包括但不限于：\n"
        "  - 所有权/指代：我的、你/你的、他/他的、她/她的、它/它的、别人/别人的、自己的\n"
        "  - 指示代词：这个、那个、这些、那些\n"
        "  - 主观/偏好/关系：我最喜欢的、常用的、重要的、给我的、帮我的\n"
        "  - 时间/状态：刚才的、之前的、新的、旧的\n"
        "- 必须保留（如果出现）：\n"
        "  - 颜色：红色、蓝色、透明、白色、黑色（必须严格遵守，只能是颜色，不能是其他描述词，一定要删除上述的数量和非视觉判别词）\n"
        "  - 形状：圆形、方形、长条形（必须严格遵守，只能是形状，不能是其他描述词，一定要删除上述的数量和非视觉判别词）\n"
        "  - 大小/程度：大、小、最大的、最小的（必须严格遵守，只能是程度，不能是其他描述词，一定要删除上述的数量和非视觉判别词）\n"
        "- 关于“的”的处理：\n"
        "  - 颜色/形状类可以去掉“的”（例如：红色的杯子 -> 红色杯子，圆形的盘子 -> 圆形盘子）。\n"
        "  - 程度/最值类必须保留“的”，不要删除（例如：最大的本子、最小的杯子、更大的盒子、比较大的箱子 都必须原样保留）。\n"
        "\n"
        "强制规则（非常重要）：\n"
        "- 如果用户不要求机器人移动/抓取/放置/检查场景，而是在问时间、天气、知识、解释、计算、闲聊，必须 action=chat，且 first_place_query/second_place_query/object_query 全部输出 \"\"。\n"
        "\n"
        "示例：\n"
        "用户：现在是几点钟\n"
        "JSON：{\"action\":\"chat\",\"first_place_query\":\"\",\"second_place_query\":\"\",\"object_query\":\"\"}\n"
        "用户：去客厅拿我的雨伞\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"客厅\",\"second_place_query\":\"\",\"object_query\":\"雨伞\"}\n"
        "用户：去客厅的桌子上拿一个红色的杯子\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"客厅\",\"second_place_query\":\"桌子\",\"object_query\":\"一个红色杯子\"}\n"
        "用户：去客厅的桌子上拿我最喜欢的那个透明杯子\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"客厅\",\"second_place_query\":\"桌子\",\"object_query\":\"透明杯子\"}\n"
        "用户：去我的书房的电脑桌上取我的黑色签字笔\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"书房\",\"second_place_query\":\"电脑桌\",\"object_query\":\"黑色签字笔\"}\n"
        "用户：去我的书房拿他的最大的本子\n"
        "JSON：{\"action\":\"fetch\",\"first_place_query\":\"书房\",\"second_place_query\":\"\",\"object_query\":\"最大的本子\"}\n"
        "用户：去客厅\n"
        "JSON：{\"action\":\"go\",\"first_place_query\":\"客厅\",\"second_place_query\":\"\",\"object_query\":\"\"}\n"
        f"用户：{user_text}\n"
        "JSON："
    )





def http_post_json(url: str, payload: Dict[str, Any], timeout_s: int = 60) -> Dict[str, Any]:
    data = json.dumps(payload, ensure_ascii=False).encode("utf-8")
    req = urllib.request.Request(
        url,
        data=data,
        headers={"Content-Type": "application/json"},
        method="POST",
    )
    with urllib.request.urlopen(req, timeout=timeout_s) as resp:
        raw = resp.read().decode("utf-8", errors="replace")
    return json.loads(raw)


def extract_first_json_object(text: str) -> Dict[str, Any]:
    """
    从模型输出里稳健地提取第一个 {...} JSON 对象（即使前后有杂质也能提取）。
    """
    # 最常见：本来就是一行 JSON
    text = text.strip()

    # 尝试直接 parse
    try:
        obj = json.loads(text)
        if isinstance(obj, dict):
            return obj
    except Exception:
        pass

    # 再用正则抓第一个 {...}
    m = re.search(r"\{.*\}", text, flags=re.DOTALL)
    if not m:
        raise ValueError(f"Model output contains no JSON object: {text!r}")

    candidate = m.group(0)
    return json.loads(candidate)
    
    
def _strip_de(s: str) -> str:
    return re.sub(r"\s*的\s*", "", s).strip()
    
def _clean_first_place(s: str) -> str:
    s = str(s).strip()
    # 连续去掉多层前缀（例如“我的这个书房”）
    while True:
        new_s = _PLACE_NON_SENSE_PREFIX.sub("", s).strip()
        if new_s == s:
            break
        s = new_s
    # 去掉开头残留的“的”
    if s.startswith("的"):
        s = s[1:].strip()
    return s

def _clean_second_place(s: str) -> str:
    s = _strip_de(str(s))
    for w in _BANNED_DIR_WORDS:
        s = s.replace(w, "")
    return s.strip()


def normalize_to_schema(obj: Dict[str, Any]) -> Dict[str, str]:
    """
    把模型输出“规范化”为:
    {"action": "...", "place_query": "...", "object_query": "..."}
    - 忽略多余字段
    - 若模型给了 color 等字段，把它合并到 object_query 前缀
    """
    action = str(obj.get("action", "")).strip()
    #place = str(obj.get("place_query", "")).strip()
    #objq = str(obj.get("object_query", "")).strip()
    
    #first_place = _strip_de(obj.get("first_place_query", ""))
    first_place = _clean_first_place(obj.get("first_place_query", ""))
    second_place = _clean_second_place(obj.get("second_place_query", ""))
    second_place = _clean_first_place(second_place)
    object_query = _clean_first_place(obj.get("object_query", ""))
    object_query = _strip_de(object_query)

    # action 兜底：不合法就置空，方便你后续策略处理
    if action not in ALLOWED_ACTIONS:
        action = ""

    # 如果模型额外给了 color/数量等，把它并入 object_query（你也可以改成别的策略）
    #color = str(object_query.get("color", "")).strip()
    color = _strip_de(obj.get("color", ""))  # 模型若没给就是空串
    #if color and object_query and color not in object_query:
     #   object_query = f"{color}{objq}"
    #elif color and not objq:
     #   object_query = color
    if color:
        # 如果 object_query 已经包含颜色，就不重复加
        if object_query and (color not in object_query):
            object_query = f"{color}{object_query}"
        elif not object_query:
            object_query = color

    return {
        "action": action,
        "first_place_query": first_place,
        "second_place_query": second_place,
        "object_query": object_query,
    }


def main() -> int:
    print("Interactive llama.cpp parser (Ctrl+C to quit)")
    print(f"Server: {LLAMA_URL}")
    print("Enter Chinese command text, e.g. 去客厅的桌子上拿红色杯子")
    print("-" * 60)

    while True:
        try:
            user_text = input("You> ").strip()
        except (EOFError, KeyboardInterrupt):
            print("\nBye.")
            return 0

        if not user_text:
            continue

        payload = {
            "model": "local",
            "temperature": 0,
            "prompt": build_prompt(user_text),
            "max_tokens": 120,
            "stop": ["\n"],
        }

        try:
            resp = http_post_json(LLAMA_URL, payload, timeout_s=120)
            raw_text = resp["choices"][0]["text"]
            print("\n[raw model text]")
            print(raw_text)

            parsed = extract_first_json_object(raw_text)
            normalized = normalize_to_schema(parsed)

            print("\n[parsed json]")
            print(json.dumps(parsed, ensure_ascii=False))

            print("\n[normalized schema json]")
            print(json.dumps(normalized, ensure_ascii=False))
            print("-" * 60)

        except Exception as e:
            print(f"\nERROR: {e}")
            print("-" * 60)

    # unreachable
    # return 0


if __name__ == "__main__":
    raise SystemExit(main())

