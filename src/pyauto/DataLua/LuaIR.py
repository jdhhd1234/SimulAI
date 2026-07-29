from luaparser import ast, astnodes
from pathlib import Path

#===================
#ReadFile
#===================
def extract_value(node):
    """AST 노드 종류에 따라 실제 값(문자열, 숫자, 변수명 등)을 추출하는 함수"""
    if node is None:
        return None
    elif isinstance(node, astnodes.String):
        return f'"{node.s}"'
    elif isinstance(node, astnodes.Number):
        return node.n
    elif isinstance(node, astnodes.Name):
        return node.id
    elif isinstance(node, astnodes.TrueExpr):
        return True
    elif isinstance(node, astnodes.FalseExpr):
        return False
    elif isinstance(node, astnodes.Nil):
        return "nil"
    elif isinstance(node, astnodes.Table):
        return "{...} (Nested Table)"
    else:
        # 기타 표현식(계산식, 함수 호출 등)인 경우 노드 클래스명 반환
        return f"<{type(node).__name__}>"


def ReadAllLuaFolder(scripts_dir: Path):
    KeyValue = []
    
    for lua_path in scripts_dir.rglob("*.lua"):
        print(f"\n=== File Parsing...: {lua_path.name} ===")

        try:
            # 파일 읽기 및 AST 변환
            code = lua_path.read_text(encoding="utf-8")
            tree = ast.parse(code)

            # AST 내부에서 모든 Table 노드 찾기
            table_count = 0
            
            
            for node in ast.walk(tree):
                if isinstance(node, astnodes.Table):
                    table_count += 1
                    print(f"\n  [Table #{table_count}]")

                    # Table 내의 fields(Key-Value 목록) 순회
                    for idx, field in enumerate(node.fields, start=1):
                        # Key 추출 (명시적 키가 없으면 배열 인덱스 사용)
                        if field.key is not None:
                            key = extract_value(field.key)
                            KeyValue.append(key)
                        else:
                            key = f"[{idx}]"  # 인덱스 생략된 리스트 형태 (e.g., {"a", "b"})

                        # Value 추출
                        value = extract_value(field.value)
                        KeyValue.append(value)

            if table_count == 0:
                pass

        except Exception as e:
            print(f"Parsing Error ({lua_path.name}): {e}")
            
    return KeyValue
            
            
data = ReadAllLuaFolder(Path("./src/ini_fld/DebugTestINI/Lua"))
print(data)