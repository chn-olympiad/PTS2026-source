#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> a(n);
    int pd=0,bj=-1;
    for(int i=0;i<n;i++) a[i]=n;
    for(int i=0;i<n-1;i++)
    {
		a[i]=query(i+1,n-1);
		if(!a[i])
		{
			bj=i;
			pd=1;
			break;
		}
    }
    if(pd){
      for(int i=n-1;i>bj;i--)
        {a[i]=query(0,i-1);}}
    else {a[n-1]=0;}
    std::vector<int> b(n+10);
    std::vector<int> t(n+10);
    for(int i=0;i<n;i++) {b[i]=n; t[i]=0;}
    t[a[0]]=t[a[n-1]]=t[0]=1;
    b[0]=a[0];
    b[n-1]=a[n-1];
    b[bj]=0;
    for(int i=bj-1;i>0;i--) if(a[i]<a[i-1]) {t[a[i]]=1; b[i]=a[i];}
    for(int i=bj+1;i<n-1;i++) if(a[i]<a[i+1]) {t[a[i]]=1; b[i]=a[i];}
    int tot=0;
    int l=bj,r=bj,m=1;
    while(m<n&&tot<n)
    {
		m++;
		while(t[tot]) tot++;
		if(b[l]<n&&l>0) {l--; continue;}
		if(b[r]<n&&r<n-1) {r++; continue;}
		if(b[l]==n&&tot>a[l]) {b[l]=tot; l--; tot++; continue;}
		if(b[r]==n&&tot>a[r]) {b[r]=tot; r++; tot++; continue;}
    }
    for(int i=0;i<n;i++) a[i]=b[i];
    return a;
}
