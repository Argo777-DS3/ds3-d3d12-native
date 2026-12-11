# I-0144 emissive census: per-piece summary of a join_census.py output into <out.tsv>, the per-bonfire one printed (stdout). usage: summarize.py <parts.tsv> <out.tsv>
import csv,sys,collections,statistics
rows=list(csv.DictReader(open(sys.argv[1],encoding='utf-8'),delimiter='\t'))
bypiece=collections.OrderedDict()
for r in rows:
    if r['part']=='(none)': continue
    bypiece.setdefault((r['map'],r['piece']),[]).append(r)
w=csv.writer(open(sys.argv[2],'w',encoding='utf-8',newline=''),delimiter='\t',lineterminator='\n')
w.writerow(['map','piece','n_parts','min_dist_to_bonfire_centre_m','nearest_bonfire_of_closest_part','closest_part','closest_part_centre','materials'])
bonc=collections.defaultdict(lambda:[0,1e9,''])
for (m,p),rs in bypiece.items():
    b=min(rs,key=lambda r:float(r['dist_centre_m'] or 1e9))
    w.writerow([m,p,len(rs),b['dist_centre_m'],b['nearest_bonfire_to_centre'],b['part'],b['centre'],b['matched_materials']])
    for r in rs:
        k=(m,r['nearest_bonfire_to_centre']); d=float(r['dist_centre_m'] or 1e9); bonc[k][0]+=1
        if d<bonc[k][1]: bonc[k][1]=d; bonc[k][2]=r['part']
print('per nearest bonfire (map, bonfire): n_parts, min_dist, part')
for k,v in sorted(bonc.items()): print(k,v)
