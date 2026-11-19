import json, glob, sys
def add(name, key, val, state=None, score=None):
    p = name if name.endswith('.unit.json') else glob.glob('src/**/' + name + '.unit.json', recursive=True)[0]
    raw = open(p, encoding='utf-8').read(); j = json.loads(raw)
    l = raw.split('\n')[1]; ind = len(l) - len(l.lstrip(' ')) or 1
    j[key] = val
    if state: j['state'] = state
    if score is not None: j['score'] = score
    open(p, 'w', encoding='utf-8', newline='\n').write(json.dumps(j, indent=ind, ensure_ascii=all(ord(c) < 128 for c in raw)) + ('\n' if raw.endswith('\n') else ''))
    return p
