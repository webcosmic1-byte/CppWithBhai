// ---- chhote helpers ----
function escapeHtml(s) {
  return String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
}

// poori markdown rendering md.js ke renderMd() me hai
function fmt(s) {
  return renderMd(s);
}

const chatEl = () => document.getElementById('chat');

function addMsg(role, html, id) {
  const wrap = document.createElement('div');
  wrap.className = 'msg ' + role;
  const bubble = document.createElement('div');
  bubble.className = 'bubble';
  bubble.innerHTML = html;
  wrap.appendChild(bubble);

  if (role === 'bot' && id) {
    const acts = document.createElement('div');
    acts.className = 'acts';
    ['txt', 'md', 'pdf', 'html', 'svg'].forEach(f => {
      const b = document.createElement('button');
      b.className = 'btn';
      b.textContent = f.toUpperCase();
      b.onclick = () => { window.location.href = '/export/' + id + '?fmt=' + f; };
      acts.appendChild(b);
    });
    bubble.appendChild(acts);
  }
  chatEl().appendChild(wrap);
  chatEl().scrollTop = chatEl().scrollHeight;
  return wrap;
}

function addFileCard(f) {
  const card = document.createElement('div');
  card.className = 'card';
  let html = '<div class="name">' + escapeHtml(f.name) + '</div>';
  html += '<div class="muted">' + escapeHtml(f.mime || '') + ' · ' + f.size + ' B</div>';

  if (f.kind === 'image') {
    html += '<img src="/file/' + f.id + '" alt="' + escapeHtml(f.name) + '">';
  } else if (f.kind === 'pdf') {
    html += '<iframe src="/file/' + f.id + '"></iframe>';
  } else if (f.kind === 'text') {
    html += '<pre id="pv_' + f.id + '">loading...</pre>';
    fetch('/file/' + f.id).then(r => r.text()).then(t => {
      const el = document.getElementById('pv_' + f.id);
      if (el) el.textContent = t.slice(0, 400);
    }).catch(() => {});
  }
  html += '<a href="/file/' + f.id + '" target="_blank">download</a>';
  if (f.kind !== 'text') html += ' <span class="muted">preview only</span>';
  card.innerHTML = html;
  document.getElementById('files').appendChild(card);
  return card;
}
