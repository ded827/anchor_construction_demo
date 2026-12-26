# SiteLedger • Summerland Farms

Open public/index.html in a modern browser. The C11 module is compiled to WebAssembly and embedded in this file. No runtime installation, CDN, database or build step is needed to try the demo. For an iPad, host public/index.html on a static HTTPS site and open the link in Safari.

## Walkthrough

1. Check Job Cost for two sample reports, including the loss on 24-inch pipe.
2. Open Daily Report and choose a date other than December 18 or 19, 2026.
3. Select the C900 water line. Enter 200 LF installed, 200 LF material and eight operator hours. Earned value should be $9,800 and margin $5,960.
4. Submit and open either manager alert. Check history and the updated dashboard.
5. Reset returns to two sample reports. Start with no reports clears the demo. Both actions offer a brief Undo.

## Source and build

ledger.c handles bid data, sample rates, validation, report storage in memory, alert flags, line costs and project aggregation. Values use hundredths of a unit and integer cents with half-up rounding per component. template.html handles the browser presentation, dates, sample inputs and localStorage. build.py embeds ledger.wasm into public/index.html.

Rebuild from this directory with Python 3 and Zig 0.13.0 as a C compiler. Set ZIG to the compiler path if zig is not on PATH.

    python build.py

Optional smoke tests with Python Playwright and Chromium

    python -m pip install playwright
    python -m playwright install chromium
    python test.py

Set CHROMIUM to use a specific Chromium executable. Tests open an isolated browser and write a screenshot to the parent directory.

## Demo boundaries

Only one project and one report per work date. Up to 1,000 reports. The demo rates are illustrative. Actual cost follows the linked demo's labor, equipment and material model. Overhead, payroll reconciliation, fleet maintenance, access control and real messaging are outside this version. Alerts and data are local to one browser profile and origin. File URL storage may vary by browser. Do not enter real payroll data. This is a demonstration, not a production accounting system.
