// Chhota markdown renderer: heading, bold, italic, list, code, link, inline code
function mdEscape(s) {
  return String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
}
function renderMd(text) {
  const lines = String(text).split('\n');
  let html = '';
  let inList = false;
  let inCode = false;
  let code = '';

  function inline(s) {
    let o = mdEscape(s);
    o = o.replace(/`([^`]+)`/g, '<code>$1</code>');
    o = o.replace(/\*\*([^*]+)\*\*/g, '<strong>$1</strong>');
    o = o.replace(/(^|[^*])\*([^*\n]+)\*/g, '$1<em>$2</em>');
    o = o.replace(/\[([^\]]+)\]\((https?:[^)\s]+)\)/g, '<a href="$2" target="_blank" rel="noopener">$1</a>');
    return o;
  }
  function splitRow(line) {
    let s = line.trim();
    if (s.charAt(0) === '|') s = s.slice(1);
    if (s.charAt(s.length - 1) === '|') s = s.slice(0, -1);
    return s.split('|').map(x => x.trim());
  }
  function closeList() {
    if (inList) { html += '</ul>'; inList = false; }
  }
  for (let i = 0; i < lines.length; i++) {
    const line = lines[i];

    if (/^\s*```/.test(line)) {
      if (!inCode) { inCode = true; code = ''; closeList(); }
      else {
        inCode = false;
        html += '<pre><code>' + mdEscape(code.replace(/\n$/, '')) + '</code></pre>';
      }
      continue;
    }
    if (inCode) { code += line + '\n'; continue; }

    const t = line.trim();
    if (!t) { closeList(); continue; }

    const h = t.match(/^(#{1,6})\s+(.*)$/);
    if (h) {
      closeList();
      const lvl = Math.min(h[1].length + 2, 6);
      html += '<h' + lvl + '>' + inline(h[2]) + '</h' + lvl + '>';
      continue;
    }

    // markdown table: | a | b |  ke neeche |---|---|
    if (t.charAt(0) === '|' && i + 1 < lines.length &&
        /^\|?[\s:|-]+\|?$/.test(lines[i + 1].trim()) && lines[i + 1].indexOf('-') >= 0) {
      closeList();
      const head = splitRow(t);
      i += 2;
      let body = '';
      while (i < lines.length && lines[i].trim().charAt(0) === '|') {
        const cells = splitRow(lines[i].trim());
        let row = '<tr>';
        for (let c = 0; c < cells.length; c++) row += '<td>' + inline(cells[c]) + '</td>';
        body += row + '</tr>';
        i++;
      }
      i--;
      let thead = '<tr>';
      for (let c = 0; c < head.length; c++) thead += '<th>' + inline(head[c]) + '</th>';
      html += '<table><thead>' + thead + '</tr></thead><tbody>' + body + '</tbody></table>';
      continue;
    }

    // horizontal rule: ---
    if (/^(-{3,}|\*{3,}|_{3,})$/.test(t)) {
      closeList();
      html += '<hr>';
      continue;
    }

    if (/^[-*•]\s+/.test(t)) {
      if (!inList) { html += '<ul>'; inList = true; }
      html += '<li>' + inline(t.replace(/^[-*•]\s+/, '')) + '</li>';
      continue;
    }
    if (/^\d+[.)]\s+/.test(t)) {
      if (!inList) { html += '<ul>'; inList = true; }
      html += '<li>' + inline(t.replace(/^\d+[.)]\s+/, '')) + '</li>';
      continue;
    }

    closeList();
    html += '<div>' + inline(t) + '</div>';
  }

  if (inCode) html += '<pre><code>' + mdEscape(code) + '</code></pre>';
  closeList();
  return html;
}
