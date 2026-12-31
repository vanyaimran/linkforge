import subprocess
from concurrent.futures import ThreadPoolExecutor

def run(text):
    p = subprocess.run(['./linkforge','--fast'], input=text+'\n', text=True,
                       capture_output=True, timeout=12)
    if not text.strip() or len(text)>500 or not text.isascii() or not text.isprintable():
        assert p.returncode != 0 and 'printable ASCII' in p.stderr
        return
    assert p.returncode == 0, p.stderr
    events = {}
    for line in p.stdout.splitlines():
        name,pid,data = line.split('\t')
        events[name] = (pid,data)
    order = list(events)
    for sequence in [['start','received','processing','stored','reading','result','done'],
                     ['waiting','reading','ack','done']]:
        indexes = [order.index(key) for key in sequence]
        assert indexes == sorted(indexes)
    assert len({events[k][0] for k in ['start','received','stored','reading']}) == 4
    assert events['stored'][0] == events['ack'][0]
    assert events['waiting'][0] == events['reading'][0] == events['result'][0]
    assert events['received'][1] == text
    words = text.upper().split()
    clean = ' '.join(words)
    assert events['reading'][1] == events['stored'][1] == clean
    assert events['result'][1] == f'{len(words)} {len(clean)} {sum(c.isalpha() for c in clean)} {max(words,key=len)}'

cases = ['abc','  hello   BNU  ','one TWO','a! 123','<test> & "hello"','x'*500,
         'a '*250,'','   ','z'*501,'café','a\tb']
for text in cases:
    run(text)
print('PASS: 12 input cases')
with ThreadPoolExecutor(4) as pool:
    list(pool.map(run, ['student '+str(i) for i in range(20)]))
print('PASS: 20 runs across four parallel test workers')
