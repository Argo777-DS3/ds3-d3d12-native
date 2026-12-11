# I-0149 T6b (the third step review's L1): the vertex programmes of the bodies whose G-buffer pixel programme uses
# FC_TranslucencyScale (the census's gbuf_o1y.tsv), by name: every .vpo whose name starts with the pixel programme's body up to
# `_Gbuf` (case ignored; a Phantom form's without « _Phantom »), and with --tess the PN forms' hull and domain programmes
# (.hpo, .dpo) of those bodies. Arguments: gbuf_o1y.tsv, the programmes' folder (the I0063 cache), the output list[, --tess].
import csv,os,re,sys
rows=[r for r in csv.reader(open(sys.argv[1]),delimiter='\t')][1:]
progs=os.listdir(sys.argv[2]);vl=[p for p in progs if p.lower().endswith('.vpo')]
out=set();none=[]
for r in rows:
    if r[1]!='True':continue
    m=re.match(r'(.*?)__(.*?)(_Phantom)?_gbuf',r[0],re.I);key=(m.group(1)+'__'+m.group(2)+'_gbuf').lower()
    hits=[v for v in vl if v.lower().startswith(key)]
    if not hits:none.append(r[0])
    out.update(hits)
if '--tess' in sys.argv:
    bases={v[:v.index('_PN')+3] for v in out if '_PN' in v}
    out={p for p in progs if p.endswith(('.hpo','.dpo')) and any(p.startswith(b) for b in bases)}
open(sys.argv[3],'w').write('\n'.join(sorted(out)))
print(len(out),'programmes;',len(none),'pixel programmes with no vertex programme of their own')
for n in none:print('  '+n)
