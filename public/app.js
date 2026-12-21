const inputEl = document.getElementById('msg');
const fileEl = document.getElementById('file');
const statusEl = document.getElementById('status');
const history = [];
const fileIds = [];
let pending = 0;

document.getElementById('send').onclick = send;
inputEl.addEventListener('keydown', e => {
  if (e.key === 'Enter' && !e.shiftKey) {
    e.preventDefault();
    send();
  }
});
fileEl.addEventListener('change', () => {
  Array.from(fileEl.files).forEach(upload);
  fileEl.value = '';
});

async function send() {
  if (pending > 0) {
    statusEl.textContent = 'file upload ho raha hai, 1 sec ruko...';
    return;
  }
  const text = inputEl.value.trim();
  if (!text) return;
  inputEl.value = '';
  addMsg('user', fmt(text));
  history.push({ role: 'user', content: text });

  statusEl.innerHTML = '<span class="spin"></span> soch raha hoon...';
  try {
    const res = await fetch('/api/chat', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ messages: history.slice(-8), files: fileIds.slice() })
    });
    const d = await res.json();
    if (!d.ok) throw new Error(d.error || 'server error');
    addMsg('bot', fmt(d.reply), d.id);
    history.push({ role: 'assistant', content: d.reply });
    statusEl.textContent = 'tokens ' + (d.tokens || 0);
  } catch (e) {
    addMsg('bot', 'Error: ' + escapeHtml(e.message));
    statusEl.textContent = 'error';
  }
  fileIds.length = 0;
}

async function upload(f) {
  if (f.size > 5 * 1024 * 1024) {
    addMsg('bot', 'File 5MB se badi hai: ' + escapeHtml(f.name));
    return;
  }
  const reader = new FileReader();
  reader.onload = async () => {
    pending++;
    try {
      const b64 = String(reader.result).split(',')[1] || '';
      const body = { name: f.name, data: b64 };
      if (f.type) body.mime = f.type;
      const res = await fetch('/api/upload', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(body)
      });
      const d = await res.json();
      if (!d.ok) throw new Error(d.error || 'upload fail');
      fileIds.push(d.id);
      addFileCard(d);
      statusEl.textContent = d.kind === 'text'
        ? 'file attach hui (bot ko jayegi)'
        : 'file attach hui (preview + bot ko naam jayega)';
    } catch (e) {
      addMsg('bot', 'Upload error: ' + escapeHtml(e.message));
    } finally {
      pending--;
    }
  };
  reader.readAsDataURL(f);
}

// sab load ho gaya - page ke watchdog ke liye
window.__ready = true;
statusEl.textContent = "ready";
