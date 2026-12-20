# ReelMetric — Movie Hit or Flop Analysis

A responsive, browser-based movie box-office analysis project. Enter a movie name, production budget, worldwide collection, audience rating and genre to receive a simplified estimated verdict.

## Features
- Responsive cinematic dashboard UI
- Movie input form with validation
- Estimated verdict: Flop, Average, Hit or Blockbuster
- Collection-to-budget ratio, gross surplus and weighted score
- Explanation of the verdict and model limitations
- Demo data button
- No API key, database or external backend required

## Run locally
Open `index.html` in a browser, or run a local static server:

```bash
python -m http.server 5500
```

Then visit `http://localhost:5500`.

## Deploy on Vercel
Import the GitHub repository into Vercel and set **Root Directory** to `movie-hit-flop-analysis`. The project is a static HTML/CSS/JavaScript site; no build command or environment variables are required.

## Model logic
Let `ratio = worldwide collection / production budget`.

| Ratio | Simplified estimate |
| --- | --- |
| Below 1.0x | Flop |
| 1.0x to below 1.5x | Average |
| 1.5x to below 2.5x | Hit |
| 2.5x or above | Blockbuster |

The displayed score combines a capped collection-ratio score (75%) with the audience rating (25%).

## Important limitation
This is an educational, rule-based estimate — not a real-world or official trade verdict. Worldwide gross collection is not the same as producer/distributor revenue. The model does not include distributor share, taxes, marketing and publicity spend, theatre rentals, release costs, OTT, satellite or music rights. Actual hit/flop classifications vary by market and trade methodology.
