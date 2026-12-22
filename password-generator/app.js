const $ = id => document.getElementById(id);
const groups = {
  upper: "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
  lower: "abcdefghijklmnopqrstuvwxyz",
  numbers: "0123456789",
  symbols: "!@#$%^&*()-_=+[]{};:,.?/|~"
};
const similar = /[il1Lo0O]/g;
let currentPassword = "";
function secureIndex(max) {
  if (!Number.isInteger(max) || max < 1 || max > 256) throw new Error("Invalid character pool.");
  const limit = Math.floor(256 / max) * max;
  const bytes = new Uint8Array(1);
  let value;
  do { crypto.getRandomValues(bytes); value = bytes[0]; } while (value >= limit);
  return value % max;
}
function shuffle(values) {
  for (let i = values.length - 1; i > 0; i--) {
    const j = secureIndex(i + 1);
    [values[i], values[j]] = [values[j], values[i]];
  }
  return values;
}
function generate() {
  if (!globalThis.crypto?.getRandomValues) {
    showToast("Secure browser randomness is unavailable."); return;
  }
  const enabled = Object.keys(groups).filter(key => $(key).checked);
  if (!enabled.length) { showToast("Select at least one character type."); return; }
  const omit = $("exclude").checked;
  const clean = s => omit ? s.replace(similar, "") : s;
  const pools = enabled.map(key => clean(groups[key])).filter(Boolean);
  if (!pools.length) { showToast("No characters available with these settings."); return; }
  const length = Number($("length").value);
  const all = pools.join("");
  const chars = pools.map(pool => pool[secureIndex(pool.length)]);
  while (chars.length < length) chars.push(all[secureIndex(all.length)]);
  currentPassword = shuffle(chars).join("");
  $("password").value = currentPassword;
  updateStrength(currentPassword, all.length);
}
function updateStrength(password, poolSize) {
  const entropy = password.length * Math.log2(poolSize);
  const score = Math.max(0, Math.min(100, entropy / 2));
  $("strengthBar").style.width = score + "%";
  const label = entropy >= 100 ? "VERY STRONG" : entropy >= 75 ? "STRONG" : entropy >= 55 ? "GOOD" : "FAIR";
  $("strengthText").textContent = label;
}
function showToast(message) {
  const toast = $("toast"); toast.textContent = message; toast.classList.add("show");
  clearTimeout(showToast.timer); showToast.timer = setTimeout(() => toast.classList.remove("show"), 1800);
}
$("generate").addEventListener("click", generate);
$("length").addEventListener("input", () => { $("lengthValue").textContent = $("length").value + " CHARACTERS"; });
$("copy").addEventListener("click", async () => {
  if (!currentPassword) { showToast("Generate a password first."); return; }
  try {
    await navigator.clipboard.writeText(currentPassword);
    showToast("Password copied to clipboard.");
  } catch {
    $("password").select();
    const copied = document.execCommand("copy");
    showToast(copied ? "Password copied." : "Copy unavailable — select and copy manually.");
  }
});
generate();