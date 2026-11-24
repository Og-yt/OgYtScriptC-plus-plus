from flask import Flask, render_template
from ogyt import *

app = Flask(__name__)


@app.get("/")
def manual():
    return render_template("index.html")


@app.get("/math-functions")
def math_functions():
    categories = sorted({item["category"] for item in ogytMath.MATH_FUNCTIONS})
    return render_template(
        "math-functions.html",
        functions=ogytMath.MATH_FUNCTIONS,
        categories=categories,
    )


@app.get("/programmer-functions")
def programmer_functions():
    categories = sorted({item["category"] for item in ogytProgrammer.PROGRAMMER_FUNCTIONS})
    return render_template(
        "programmer-functions.html",
        functions=ogytProgrammer.PROGRAMMER_FUNCTIONS,
        categories=categories,
    )


if __name__ == "__main__":
    app.run(host="127.0.0.1", port=5000, debug=False, use_reloader=True)