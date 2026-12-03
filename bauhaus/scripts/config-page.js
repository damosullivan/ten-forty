#!/usr/bin/env node
/* Renders the Bauhaus style picker to docs/bauhaus/config.html.
 *
 *   node scripts/config-page.js --write   # regenerate after changing the page
 *   node scripts/config-page.js --check   # fail if the page is stale
 *
 * GitHub Pages serves the file as-is. The phone opens
 *   https://damosullivan.github.io/ten-forty/bauhaus/config.html?v=1.1.2
 * with the current style in the fragment. The page returns {Style:n} through
 * pebblejs://close.
 *
 * The repository is still named ten-forty; if it becomes pebble, update this
 * comment and CONFIG_URL in src/pkjs/index.js.
 */
'use strict';

var fs = require('fs');
var path = require('path');

var OUT = path.join(__dirname, '..', '..', 'docs', 'bauhaus', 'config.html');
var DEFAULT_STYLE = 1;

var STYLES = [
  { value: 1, key: 'red', label: 'Red date' },
  { value: 0, key: 'black', label: 'Black date' },
  { value: 2, key: 'inverted', label: 'Inverted' },
  { value: 3, key: 'below', label: 'Date below' }
];

function styleLabel(value) {
  for (var i = 0; i < STYLES.length; i++) {
    if (STYLES[i].value === value) return STYLES[i].label;
  }
  return '';
}

function esc(s) {
  return String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;')
                  .replace(/>/g, '&gt;').replace(/"/g, '&quot;');
}

/* A small face preview. The dial is drawn at 10:10; the date window or the
 * date line is the only thing that differs between the four cards. */
function preview(style) {
  var bg = style === 2 ? '#111' : '#fff';
  var ink = style === 2 ? '#fff' : '#111';
  var win = style === 1 ? '#c8102e' : (style === 2 ? '#fff' : '#111');
  var winInk = style === 2 ? '#111' : '#fff';
  var cx = 56;
  var cy = style === 3 ? 62 : 70;
  var r = 46;

  function pt(deg, len) {
    var a = deg * Math.PI / 180;
    return [cx + len * Math.sin(a), cy - len * Math.cos(a)];
  }

  var s = '<svg viewBox="0 0 112 148" role="img" aria-label="' +
          esc(styleLabel(style)) + '">';
  s += '<rect width="112" height="148" rx="7" fill="' + bg + '"/>';
  s += '<circle cx="' + cx + '" cy="' + cy + '" r="' + r +
       '" fill="none" stroke="' + ink + '" stroke-width="2"/>';

  for (var i = 1; i < 12; i++) {
    var outer = pt(i * 30, r - 1);
    var inner = pt(i * 30, r - (i === 6 || i === 9 ? 7 : 5));
    s += '<line x1="' + inner[0].toFixed(1) + '" y1="' + inner[1].toFixed(1) +
         '" x2="' + outer[0].toFixed(1) + '" y2="' + outer[1].toFixed(1) +
         '" stroke="' + ink + '" stroke-width="2"/>';
  }

  var tip = pt(0, r - 5);
  var base = pt(0, r - 12);
  s += '<polygon points="' + tip[0].toFixed(1) + ',' + tip[1].toFixed(1) + ' ' +
       (cx - 4) + ',' + base[1].toFixed(1) + ' ' +
       (cx + 4) + ',' + base[1].toFixed(1) + '" fill="' + ink + '"/>';

  var h = pt(305, 23);
  var m = pt(60, 37);
  s += '<line x1="' + cx + '" y1="' + cy + '" x2="' + h[0].toFixed(1) +
       '" y2="' + h[1].toFixed(1) + '" stroke="' + ink +
       '" stroke-width="4" stroke-linecap="round"/>';
  s += '<line x1="' + cx + '" y1="' + cy + '" x2="' + m[0].toFixed(1) +
       '" y2="' + m[1].toFixed(1) + '" stroke="' + ink +
       '" stroke-width="3" stroke-linecap="round"/>';
  s += '<circle cx="' + cx + '" cy="' + cy + '" r="2" fill="' + ink + '"/>';

  if (style === 3) {
    s += '<text x="' + cx + '" y="132" text-anchor="middle" ' +
         'font-family="-apple-system,Roboto,sans-serif" font-size="13" ' +
         'font-weight="700" fill="' + ink + '">TUE 16</text>';
  } else {
    s += '<rect x="' + (cx + 15) + '" y="' + (cy - 7) +
         '" width="24" height="14" fill="' + win + '"/>';
    s += '<text x="' + (cx + 27) + '" y="' + (cy + 4) +
         '" text-anchor="middle" font-family="-apple-system,Roboto,sans-serif" ' +
         'font-size="9" font-weight="700" fill="' + winInk + '">16</text>';
  }
  s += '</svg>';
  return s;
}

function buildHtml() {
  var css = [
    'body{background:#f4f1ea;color:#111;font:15px/1.4 -apple-system,Roboto,sans-serif;margin:0;padding:18px}',
    'h1{font-size:20px;letter-spacing:-.01em;margin:0 0 4px}',
    'p.sub{color:#6b6b6b;font-size:13px;margin:0 0 16px}',
    '.grid{display:grid;grid-template-columns:1fr 1fr;gap:12px}',
    'label.card{display:block;background:#fff;border:2px solid transparent;border-radius:10px;padding:8px;text-align:center;cursor:pointer;box-shadow:0 1px 2px rgba(0,0,0,.06)}',
    'label.card.selected{border-color:#111}',
    'input{position:absolute;opacity:0;width:1px;height:1px}',
    'svg{width:100%;height:auto;display:block;border-radius:6px}',
    'span{display:block;font-size:13px;font-weight:600;margin-top:8px}',
    'button{width:100%;margin-top:20px;padding:14px;font-size:15px;font-weight:700;background:#111;color:#fff;border:0;border-radius:8px}',
    'small{display:block;color:#777;font-size:12px;margin-top:12px}'
  ].join('');

  var body = '';
  for (var i = 0; i < STYLES.length; i++) {
    body += '<label class="card"><input type="radio" name="style" value="' +
            STYLES[i].value + '">' + preview(STYLES[i].value) +
            '<span>' + esc(STYLES[i].label) + '</span></label>';
  }

  var js = [
    'var h=(location.hash||"").slice(1);',
    'var o={};',
    'try{o=h?JSON.parse(decodeURIComponent(h)):{};}catch(e){}',
    'var s=parseInt(o.Style,10);',
    'if(isNaN(s)||s<0||s>' + (STYLES.length - 1) + ')s=' + DEFAULT_STYLE + ';',
    'var r=document.getElementsByName("style");',
    'function sync(){',
    '  var c=document.getElementsByClassName("card");',
    '  for(var i=0;i<c.length;i++){',
    '    var on=c[i].getElementsByTagName("input")[0].checked;',
    '    c[i].className="card"+(on?" selected":"");',
    '  }',
    '}',
    'for(var i=0;i<r.length;i++){r[i].onchange=sync;if(parseInt(r[i].value,10)===s)r[i].checked=true;}',
    'sync();',
    'document.getElementById("save").onclick=function(){',
    '  var v=' + DEFAULT_STYLE + ';',
    '  for(var i=0;i<r.length;i++)if(r[i].checked)v=parseInt(r[i].value,10);',
    '  document.location="pebblejs://close#"+encodeURIComponent(JSON.stringify({Style:v}));',
    '};'
  ].join('');

  return '<!doctype html><html><head><meta charset="utf-8">' +
         '<meta name="viewport" content="width=device-width,initial-scale=1">' +
         '<title>Bauhaus</title><style>' + css + '</style></head><body>' +
         '<h1>Bauhaus</h1>' +
         '<p class="sub">Choose the dial. The watch keeps the setting and ' +
         'redraws immediately.</p>' +
         '<div class="grid">' + body + '</div>' +
         '<button id="save">Save</button>' +
         '<small>Red is the default. On 1-bit watches the red window falls back to black. ' +
         'The date-below style uses a slightly smaller dial on the round screens.</small>' +
         '<script>' + js + '<\/script></body></html>\n';
}

var html = buildHtml();
var mode = process.argv[2];

if (mode === '--write') {
  fs.mkdirSync(path.dirname(OUT), { recursive: true });
  fs.writeFileSync(OUT, html);
  console.log('wrote ' + path.relative(process.cwd(), OUT) + ' (' +
              html.length + ' bytes)');
} else if (mode === '--check') {
  var current = null;
  try { current = fs.readFileSync(OUT, 'utf8'); } catch (e) { /* missing */ }
  if (current !== html) {
    console.error('../docs/bauhaus/config.html is out of date with scripts/config-page.js');
    console.error('run: node scripts/config-page.js --write');
    process.exit(1);
  }
  console.log('config page is up to date');
} else {
  console.error('usage: node scripts/config-page.js --write|--check');
  process.exit(2);
}
