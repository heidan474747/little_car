import re, sys, zlib

def tokenize_stream(data):
    """Yield (op, operands) from a content stream, minimal PDF parser."""
    out = []
    i = 0
    n = len(data)
    stack = []
    while i < n:
        c = data[i:i+1]
        if c in b' \t\r\n\f\x00':
            i += 1
            continue
        if c == b'%':
            j = data.find(b'\n', i)
            i = n if j < 0 else j + 1
            continue
        if c == b'(':
            # literal string
            depth = 1
            i += 1
            buf = bytearray()
            while i < n and depth:
                ch = data[i:i+1]
                if ch == b'\\':
                    nxt = data[i+1:i+2]
                    mapping = {b'n': b'\n', b'r': b'\r', b't': b'\t', b'b': b'\b', b'f': b'\f',
                               b'(': b'(', b')': b')', b'\\': b'\\'}
                    if nxt in mapping:
                        buf += mapping[nxt]; i += 2
                    elif nxt.isdigit():
                        m = re.match(rb'[0-7]{1,3}', data[i+1:i+4])
                        if m:
                            buf.append(int(m.group(0), 8) & 0xFF)
                            i += 1 + len(m.group(0))
                        else:
                            buf += nxt; i += 2
                    elif nxt in (b'\n', b'\r'):
                        i += 2
                    else:
                        buf += nxt; i += 2
                elif ch == b'(':
                    depth += 1; buf += ch; i += 1
                elif ch == b')':
                    depth -= 1
                    if depth:
                        buf += ch
                    i += 1
                else:
                    buf += ch; i += 1
            stack.append(('str', bytes(buf)))
            continue
        if c == b'<':
            if data[i:i+2] == b'<<':
                stack.append(('dictstart', b'<<')); i += 2; continue
            j = data.find(b'>', i)
            hexs = data[i+1:j]
            hexs = re.sub(rb'[^0-9A-Fa-f]', b'', hexs)
            if len(hexs) % 2:
                hexs += b'0'
            stack.append(('str', bytes.fromhex(hexs.decode())))
            i = j + 1
            continue
        if c == b'>':
            if data[i:i+2] == b'>>':
                stack.append(('dictend', b'>>')); i += 2; continue
            i += 1; continue
        if c == b'[':
            stack.append(('arrstart', b'[')); i += 1; continue
        if c == b']':
            stack.append(('arrend', b']')); i += 1; continue
        if c == b'/':
            m = re.match(rb'/[^\s\[\]<>()/%{}]*', data[i:])
            stack.append(('name', m.group(0)[1:])); i += len(m.group(0)); continue
        m = re.match(rb'[+-]?(?:\d+\.?\d*|\.\d+)', data[i:])
        if m:
            stack.append(('num', float(m.group(0)))); i += len(m.group(0)); continue
        m = re.match(rb'[A-Za-z\'"*]+', data[i:])
        if m:
            op = m.group(0)
            i += len(op)
            out.append((op, stack))
            stack = []
            continue
        i += 1
    return out


def decode_filters(raw, dic):
    filt = dic.get('Filter')
    if filt is None:
        return raw
    if isinstance(filt, str):
        filt = [filt]
    data = raw
    parms = dic.get('DecodeParms')
    if isinstance(parms, dict):
        parms = [parms]
    if parms is None:
        parms = [None] * len(filt)
    for f, p in zip(filt, parms):
        if f in ('FlateDecode', 'Fl'):
            try:
                data = zlib.decompress(data)
            except Exception:
                try:
                    data = zlib.decompressobj().decompress(data)
                except Exception:
                    return b''
        else:
            return b''
    return data


def parse_objects(raw):
    objs = {}
    for m in re.finditer(rb'(\d+)\s+(\d+)\s+obj\b', raw):
        num = int(m.group(1))
        start = m.end()
        end = raw.find(b'endobj', start)
        if end < 0:
            end = len(raw)
        body = raw[start:end]
        objs[num] = body
    return objs


def get_stream_dict(body):
    i = body.find(b'stream')
    if i < 0:
        return None, None
    head = body[:i]
    dic = parse_dict(head)
    rest = body[i+6:]
    if rest.startswith(b'\r\n'):
        rest = rest[2:]
    elif rest.startswith(b'\n') or rest.startswith(b'\r'):
        rest = rest[1:]
    j = rest.rfind(b'endstream')
    if j >= 0:
        rest = rest[:j]
    return dic, rest


def parse_dict(head):
    """Very small dict parser: returns dict of name->value for simple keys."""
    d = {}
    for m in re.finditer(rb'/(\w+)\s*(\[[^\]]*\]|<<[^>]*>>|/[^\s\[\]<>()/]+|\([^)]*\)|[\d.+-]+)', head):
        k = m.group(1).decode('latin-1')
        v = m.group(2)
        if v.startswith(b'/'):
            d[k] = v[1:].decode('latin-1')
        elif v.startswith(b'['):
            items = re.findall(rb'/([^\s\[\]]+)', v)
            if items:
                d[k] = [x.decode('latin-1') for x in items]
        elif v.startswith(b'<<'):
            d[k] = parse_dict(v)
    return d


def decode_text_string(sbytes):
    # PDFDocEncoding fallback / UTF-16BE with BOM / GBK heuristic
    if sbytes.startswith(b'\xfe\xff'):
        try:
            return sbytes[2:].decode('utf-16-be')
        except Exception:
            pass
    out_cp = []
    ok = True
    try:
        return sbytes.decode('gbk')
    except Exception:
        ok = False
    if not ok:
        return sbytes.decode('latin-1')


def extract(path):
    raw = open(path, 'rb').read()
    objs = parse_objects(raw)
    # Find pages' content streams: just decompress every stream that contains text ops
    pages_text = {}
    for num, body in objs.items():
        dic, stream = get_stream_dict(body)
        if dic is None or stream is None:
            continue
        subtype = dic.get('Subtype')
        if subtype in ('Image', 'XML'):
            continue
        data = decode_filters(stream, dic)
        if not data:
            continue
        if b'BT' not in data and b'Tj' not in data and b'TJ' not in data:
            continue
        txt = stream_to_text(data)
        if txt.strip():
            pages_text[num] = txt
    return pages_text


def stream_to_text(data):
    lines = []
    cur = []
    for op, stack in tokenize_stream(data):
        if op in (b'Tj', b"'", b'"', b'TJ'):
            # gather strings
            strs = []
            for kind, val in stack:
                if kind == 'str':
                    strs.append(val)
            s = ''.join(decode_text_string(x) for x in strs)
            cur.append(s)
            if op in (b"'", b'"'):
                lines.append(''.join(cur)); cur = []
        elif op in (b'Td', b'TD', b'T*', b'ET'):
            if cur:
                lines.append(''.join(cur)); cur = []
    if cur:
        lines.append(''.join(cur))
    return '\n'.join(lines)


if __name__ == '__main__':
    p = sys.argv[1]
    pages = extract(p)
    for num in sorted(pages):
        print('=== OBJ', num, '===')
        print(pages[num])
