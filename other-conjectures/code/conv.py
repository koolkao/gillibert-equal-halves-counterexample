# stdin: Zenodo 6576526 main_Graph.txt (pipe-separated, quoted). stdout: one line per graph:
# id n arc_tr edge_tr cayley ham diam girth cvt_index : nbr lists (0-based, 3 per vertex) from raw_magma_code
import csv, sys, re, io
csv.field_size_limit(10**9)
r=csv.reader(io.TextIOWrapper(sys.stdin.buffer,newline=''),delimiter='|',quotechar='"'); h=next(r); H={k:i for i,k in enumerate(h)}
for row in r:
    if len(row)!=len(h): print("BADROW",file=sys.stderr); continue
    n=int(row[H['graph_order']]); nums=list(map(int,re.findall(r'\d+',row[H['raw_magma_code']])))
    if len(nums)!=3*n: print("BADNBR",row[0],file=sys.stderr); continue
    f=lambda k: row[H[k]] or '-'
    print(row[0],n,f('is_arc_transitive'),f('is_edge_transitive'),f('is_cayley'),f('is_hamiltonian'),f('diameter'),f('girth'),f('cvt_index'),':',' '.join(str(x-1) for x in nums))
    sys.stdout.flush() if int(row[0])%1000==0 else None
