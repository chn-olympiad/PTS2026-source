#include "perm.h"
int cs;
void init(int c, int t) {
    cs=c;
    return;
}
int a[30010],p[30010],pl,pr;
std::vector<int> ans;

std::vector<int> perm(int n) {
    ans.clear();pl=1,pr=0;
    for(int i=0;i<n;i++) a[i]=-1;
    int l,r,now=1,num=0;
    for(int i=0;i<n;i++)
        if(query(i,i)==1){
            l=r=i;
            break;
        }
    a[l]=0;
    while(now!=n){
        int f=0;
        if(query(0,r)!=now){
            int ql=l;
            for(;ql>=0;ql--){
                int op=query(ql,r);
                if(op!=now){
                    f=1;
                    for(int i=ql+1;i<l;i++) pr++,p[pr]=i; 
                    l=ql;
                    a[l]=num+1;num++;
                    for(;pl<=pr;pl++){
                        if(num>=op-1) break;
                        num++,a[p[pl]]=num;
                    }
                    now=op;
                    break;
                }
            }            
        }
        else{
            int qr=r;
            for(;qr<n;qr++){
                int op=query(l,qr);
                if(op!=now){
                    f=1;
                    for(int i=r+1;i<qr;i++) pr++,p[pr]=i; 
                    r=qr;
                    a[r]=num+1;num++;
                    for(;pl<=pr;pl++){
                        if(num>=op-1) break;
                        num++,a[p[pl]]=num;
                    }
                    now=op;
                    break;
                }
            }
        }
        
    }
    for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}
