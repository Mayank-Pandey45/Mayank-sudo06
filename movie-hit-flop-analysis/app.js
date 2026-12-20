const form = document.getElementById('analysis-form');
const byId = (id) => document.getElementById(id);
const money = (value) => new Intl.NumberFormat('en-IN', { maximumFractionDigits: 1 }).format(value);

function analyseMovie({ name, budget, collection, rating, genre }) {
  const ratio = collection / budget;
  // Simplified educational estimate, not an official trade classification.
  let verdict;
  if (ratio < 1) verdict = 'Flop';
  else if (ratio < 1.5) verdict = 'Average';
  else if (ratio < 2.5) verdict = 'Hit';
  else verdict = 'Blockbuster';

  const commercialScore = Math.min(100, Math.max(0, (ratio / 3) * 100));
  const audienceScore = rating * 10;
  const score = Math.round(commercialScore * 0.75 + audienceScore * 0.25);
  const surplus = collection - budget;

  let reason = '';
  if (ratio < 1) reason = 'Worldwide collection is below the production budget. The film may need strong non-theatrical revenue to recover its costs.';
  else if (ratio < 1.5) reason = 'Collection is above the production budget, but the margin may be tight after distribution, marketing and other costs.';
  else if (ratio < 2.5) reason = 'Collection is meaningfully higher than the production budget. This is a positive simplified box-office signal.';
  else reason = 'Collection is more than 2.5 times the production budget, indicating a strong commercial signal in this simplified model.';
  if (rating >= 8) reason += ' The audience rating is also strong.';
  else if (rating < 5) reason += ' The low audience rating is a caution signal.';

  return { name, budget, collection, rating, genre, ratio, verdict, score, surplus, reason };
}

function render(result) {
  byId('empty-state').classList.add('hidden');
  byId('result-content').classList.remove('hidden');
  byId('result-movie').textContent = result.name.toUpperCase();
  byId('result-genre').textContent = result.genre.toUpperCase();
  const verdict = byId('verdict');
  verdict.textContent = result.verdict.toUpperCase();
  verdict.className = 'verdict' + (result.verdict === 'Flop' ? ' flop' : result.verdict === 'Average' ? ' average' : '');
  byId('verdict-caption').textContent = ({
    Flop: 'Weak theatrical recovery signal',
    Average: 'Moderate box-office performance',
    Hit: 'Positive box-office performance',
    Blockbuster: 'Very strong box-office performance'
  })[result.verdict];
  byId('score').textContent = result.score;
  byId('score-label').textContent = result.score + '%';
  byId('score-bar').style.width = result.score + '%';
  byId('score-ring').style.background = 'conic-gradient(var(--accent) ' + (result.score * 3.6) + 'deg, #273448 0deg)';
  byId('ratio').textContent = result.ratio.toFixed(2) + 'x';
  byId('surplus').textContent = (result.surplus >= 0 ? '+' : '−') + '₹' + money(Math.abs(result.surplus)) + ' Cr';
  byId('rating-output').textContent = result.rating.toFixed(1) + '/10';
  byId('reason').textContent = result.reason;
}

form.addEventListener('submit', (event) => {
  event.preventDefault();
  const name = byId('movie-name').value.trim();
  const budget = Number(byId('budget').value);
  const collection = Number(byId('collection').value);
  const rating = Number(byId('rating').value);
  const genre = byId('genre').value;
  if (!name || !Number.isFinite(budget) || budget <= 0 || !Number.isFinite(collection) || collection < 0 || !Number.isFinite(rating) || rating < 0 || rating > 10) {
    alert('Please enter a movie name, a budget above zero, a non-negative collection and a rating from 0 to 10.');
    return;
  }
  render(analyseMovie({ name, budget, collection, rating, genre }));
});

byId('sample-btn').addEventListener('click', () => {
  byId('movie-name').value = 'The Last Horizon';
  byId('budget').value = '120';
  byId('collection').value = '320';
  byId('rating').value = '8.1';
  byId('genre').value = 'Action';
  form.requestSubmit();
});