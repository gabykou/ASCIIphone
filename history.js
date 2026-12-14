// history.js: text-history travel (arrow keys) for ASCIIphone.
// Written with AI assistance (Claude, Anthropic); adapted and tested by Gavriela Koutsikou
inlets = 1;
outlets = 2;     // 0: the character to replay (ASCII), 1: cursor position and length

var buf = [];    // the ASCII codes, in order
var cur = 0;     // cursor: between characters, from 0 to buf.length

function report() {
    outlet(1, cur, buf.length);
}

function msg_int(code) {
    if (code == 28) {                              // left arrow
        if (cur > 0) { cur--; outlet(0, buf[cur]); }
    } else if (code == 29) {                       // right arrow
        if (cur < buf.length) { outlet(0, buf[cur]); cur++; }
    } else if (code == 8) {                        // backspace: erase the character before the cursor
        if (cur > 0) { buf.splice(cur - 1, 1); cur--; }
    } else if (code == 127) {                      // delete: erase the character after the cursor
        if (cur < buf.length) { buf.splice(cur, 1); }
    } else if ((code >= 32 && code != 127) || code == 13) {   // anything typed (and Enter)
        buf.splice(cur, 0, code);
        cur++;
    }                                              // other codes, such as up/down arrows, are ignored
    report();
}

function clear() { buf = []; cur = 0; report(); }
function moveto(n) { cur = Math.max(0, Math.min(buf.length, n)); report(); }
function play(n) { if (n >= 0 && n < buf.length) outlet(0, buf[n]); }
function show() { post(String.fromCharCode.apply(null, buf) + "\n"); }