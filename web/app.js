(function (root) {
  class ParseError extends Error {
    constructor(message) {
      super(message);
      this.name = "ParseError";
    }
  }

  class MathError extends Error {
    constructor(message) {
      super(message);
      this.name = "MathError";
    }
  }

  class Parser {
    constructor(input) {
      this.input = input;
      this.pos = 0;
    }

    parse() {
      this.skipWhitespace();
      if (this.atEnd()) {
        throw new ParseError("Empty expression");
      }

      const value = this.parseAddSub();
      this.skipWhitespace();

      if (!this.atEnd()) {
        throw new ParseError(
          `Unexpected token '${this.currentChar()}' at position ${this.pos}`
        );
      }

      return value;
    }

    parseAddSub() {
      let lhs = this.parseMulDiv();
      while (true) {
        this.skipWhitespace();
        if (this.match("+")) {
          lhs += this.parseMulDiv();
        } else if (this.match("-")) {
          lhs -= this.parseMulDiv();
        } else {
          return lhs;
        }
      }
    }

    parseMulDiv() {
      let lhs = this.parseUnary();
      while (true) {
        this.skipWhitespace();
        if (this.match("*")) {
          lhs *= this.parseUnary();
        } else if (this.match("/")) {
          const rhs = this.parseUnary();
          if (rhs === 0) {
            throw new MathError(`Division by zero at position ${this.pos}`);
          }
          lhs /= rhs;
        } else {
          return lhs;
        }
      }
    }

    parseUnary() {
      this.skipWhitespace();
      if (this.match("+")) {
        return this.parseUnary();
      }
      if (this.match("-")) {
        return -this.parseUnary();
      }
      return this.parsePrimary();
    }

    parsePrimary() {
      this.skipWhitespace();

      if (this.match("(")) {
        const value = this.parseAddSub();
        this.skipWhitespace();
        if (!this.match(")")) {
          throw new ParseError(`Missing closing ')' at position ${this.pos}`);
        }
        return value;
      }

      if (this.atEnd()) {
        throw new ParseError(`Unexpected end of expression at position ${this.pos}`);
      }

      if (this.isDigit(this.currentChar()) || this.currentChar() === ".") {
        return this.parseNumber();
      }

      throw new ParseError(
        `Invalid token '${this.currentChar()}' at position ${this.pos}`
      );
    }

    parseNumber() {
      const start = this.pos;
      let sawDigit = false;
      let sawDot = false;

      while (!this.atEnd()) {
        const ch = this.currentChar();
        if (this.isDigit(ch)) {
          sawDigit = true;
          this.pos += 1;
          continue;
        }
        if (ch === ".") {
          if (sawDot) {
            throw new ParseError(`Malformed number at position ${this.pos}`);
          }
          sawDot = true;
          this.pos += 1;
          continue;
        }
        break;
      }

      if (!sawDigit) {
        throw new ParseError(`Malformed number at position ${start}`);
      }

      const token = this.input.slice(start, this.pos);
      const value = Number(token);
      if (!Number.isFinite(value)) {
        throw new ParseError(`Number out of range at position ${start}`);
      }
      return value;
    }

    match(expected) {
      if (!this.atEnd() && this.currentChar() === expected) {
        this.pos += 1;
        return true;
      }
      return false;
    }

    skipWhitespace() {
      while (!this.atEnd() && /\s/.test(this.currentChar())) {
        this.pos += 1;
      }
    }

    atEnd() {
      return this.pos >= this.input.length;
    }

    currentChar() {
      return this.input[this.pos];
    }

    isDigit(ch) {
      return ch >= "0" && ch <= "9";
    }
  }

  function evaluateExpression(input) {
    return new Parser(input).parse();
  }

  function formatResult(value) {
    if (!Number.isFinite(value)) {
      return String(value);
    }
    return Number(value.toPrecision(15)).toString();
  }

  function isAllowedChar(ch) {
    return /[0-9+\-*/().\s]/.test(ch);
  }

  function attachUi() {
    const expressionEl = document.getElementById("expression");
    const resultEl = document.getElementById("result");
    const errorEl = document.getElementById("error");
    const keyContainer = document.querySelector(".keys");

    let expression = "";

    function render(resultText = resultEl.textContent || "0", errorText = "") {
      expressionEl.textContent = expression;
      resultEl.textContent = resultText;
      errorEl.textContent = errorText;
    }

    function evaluateCurrentExpression() {
      if (!expression.trim()) {
        render(resultEl.textContent || "0", "Expression is empty");
        return;
      }

      try {
        const value = evaluateExpression(expression);
        const resultText = formatResult(value);
        expression = resultText;
        render(resultText, "");
      } catch (err) {
        render(resultEl.textContent || "0", err.message || "Unknown error");
      }
    }

    function appendValue(value) {
      expression += value;
      render(resultEl.textContent || "0", "");
    }

    function handleAction(action) {
      if (action === "clear") {
        expression = "";
        render("0", "");
        return;
      }
      if (action === "backspace") {
        expression = expression.slice(0, -1);
        render(resultEl.textContent || "0", "");
        return;
      }
      if (action === "evaluate") {
        evaluateCurrentExpression();
      }
    }

    keyContainer.addEventListener("click", (event) => {
      const target = event.target.closest("button");
      if (!target) {
        return;
      }

      const value = target.dataset.value;
      const action = target.dataset.action;

      if (value) {
        appendValue(value);
      } else if (action) {
        handleAction(action);
      }
    });

    window.addEventListener("keydown", (event) => {
      if (event.key === "Enter" || event.key === "=") {
        event.preventDefault();
        evaluateCurrentExpression();
        return;
      }
      if (event.key === "Backspace") {
        event.preventDefault();
        expression = expression.slice(0, -1);
        render(resultEl.textContent || "0", "");
        return;
      }
      if (event.key === "Escape") {
        event.preventDefault();
        expression = "";
        render("0", "");
        return;
      }
      if (event.key.toLowerCase() === "c") {
        event.preventDefault();
        expression = "";
        render("0", "");
        return;
      }
      if (isAllowedChar(event.key)) {
        appendValue(event.key);
      }
    });

    render("0", "");
  }

  const api = {
    ParseError,
    MathError,
    evaluateExpression,
    formatResult
  };

  if (typeof module !== "undefined" && module.exports) {
    module.exports = api;
  }

  if (typeof document !== "undefined") {
    if (document.readyState === "loading") {
      document.addEventListener("DOMContentLoaded", attachUi);
    } else {
      attachUi();
    }
  }

  root.CalculatorApp = api;
})(typeof globalThis !== "undefined" ? globalThis : window);
