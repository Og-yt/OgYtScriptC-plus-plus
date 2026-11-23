from flask import Flask, render_template

app = Flask(__name__)

MATH_FUNCTIONS = [
    {
        "category": "三角関数",
        "name": "MathSin",
        "description": "sin(x) を求めます。",
        "example": 'double x = MathSin(5);\nprint(x);\n\nint a = 10;\ndouble y = MathSin(a);\nprint(y);',
    },
    {
        "category": "三角関数",
        "name": "MathCos",
        "description": "cos(x) を求めます。",
        "example": 'double x = MathCos(5);\nprint(x);\n\nint a = 10;\ndouble y = MathCos(a);\nprint(y);',
    },
    {
        "category": "三角関数",
        "name": "MathTan",
        "description": "tan(x) を求めます。",
        "example": 'double x = MathTan(5);\nprint(x);\n\nint a = 10;\ndouble y = MathTan(a);\nprint(y);',
    },
    {
        "category": "逆三角関数",
        "name": "MathASin",
        "description": "asin(x) を求めます。",
        "example": 'double x = MathASin(1);\nprint(x);\n\nint a = 0;\ndouble y = MathASin(a);\nprint(y);',
    },
    {
        "category": "逆三角関数",
        "name": "MathACos",
        "description": "acos(x) を求めます。",
        "example": 'double x = MathACos(-1);\nprint(x);\n\nint a = -1;\ndouble y = MathACos(a);\nprint(y);',
    },
    {
        "category": "逆三角関数",
        "name": "MathATan",
        "description": "atan(x) を求めます。",
        "example": 'double x = MathATan(5);\nprint(x);\n\nint a = 10;\ndouble y = MathATan(a);\nprint(y);',
    },
    {
        "category": "円",
        "name": "MathPI",
        "description": "pi, π を求めます。",
        "example": 'double x = MathPI();\nprint(x);',
    },
]

PROGRAMMER_FUNCTIONS = [
    {
        "category": "進数変換",
        "name": "BIN",
        "description": "整数値から二進数を表す文字列へ変換します。",
        "example": 'import "programmer";\n\nBIN value = 10;\nprintln(value);',
    },
    {
        "category": "進数変換",
        "name": "OCT",
        "description": "整数値から八進数を表す文字列へ変換します。",
        "example": 'import "programmer";\n\nOCT value = 10;\nprintln(value);',
    },
    {
        "category": "進数変換",
        "name": "HEX",
        "description": "整数値から十六進数を表す文字列へ変換します。",
        "example": 'import "programmer";\n\nHEX value = 255;\nprintln(value);',
    },
    {
        "category": "進数変換",
        "name": "__Base_num_N__",
        "description": "2〜62進数へ変換する汎用型です。N を進数に置き換えて使用します。",
        "example": 'import "programmer";\n\n__Base_num_3__ value = 10;\nprintln(value);',
    },
]


@app.get("/")
def manual():
    return render_template("index.html")


@app.get("/math-functions")
def math_functions():
    categories = sorted({item["category"] for item in MATH_FUNCTIONS})
    return render_template(
        "math-functions.html",
        functions=MATH_FUNCTIONS,
        categories=categories,
    )


@app.get("/programmer-functions")
def programmer_functions():
    categories = sorted({item["category"] for item in PROGRAMMER_FUNCTIONS})
    return render_template(
        "programmer-functions.html",
        functions=PROGRAMMER_FUNCTIONS,
        categories=categories,
    )


if __name__ == "__main__":
    app.run(host="127.0.0.1", port=5000, debug=False)