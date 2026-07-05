#include "perm.h"
void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
    std::vector<int>p(n,-1);
    std::set<int> s;
    std::map<int,set<pair<int,int> > > mp;
    for (int i=0; i<n; i++) {
        s.insert(i);
    }
    int l=0,r=n-1;
    while (l<r) {
        int mid=(l+r)>>1;
        //cout << l << " " << mid << " " << query(l,mid) << "\n";
        if (query(l,mid)>0) {
            r=mid;
        } else {
            l=mid+1;
        }
    }
    //cout << l << "\n";
    p[l]=0,s.erase(0);
    for (int i=1; i<n && (l!=0 || r!=n-1); i=query(l,r)) {
        //cout << i << "\n";
        int ql,qr;

        if (query(l,n-1)==i) {
            ql=0,qr=l-1;
            while (ql<qr) {
                int mid=(ql+qr+1)>>1;
                //cout << mid << " " << r << " " << query(mid,r)  <<"\n";
                if (query(mid,r)==i) {
                    qr=mid-1;
                } else {
                    ql=mid;
                }
            }
            p[ql]=i,s.erase(i);
            int o=query(ql,r);
            for (int j=ql+1,k=i+1; j<r && k<o; j++) {
                if (p[j]==-1) {
                    //cout <
                    p[j]=k,s.erase(k),k++;
                }
            }
            l=ql;
        } else {
            ql=r+1,qr=n-1;
            while (ql<qr) {

                int mid=(ql+qr)>>1;
                //cout << l << " " << mid << " " << query(l,mid)<< "\n";
                if (query(l,mid)==i) {
                    ql=mid+1;
                } else {
                    qr=mid;
                }
            }
            p[ql]=i,s.erase(i);
            int o=query(l,ql);
            for (int j=l,k=i+1; j<ql && k<o; j++) {
                if (p[j]==-1) {
                    p[j]=k,s.erase(k),k++;
                }
            }
            r=ql;
        }
    }
    for (int i=0; i<n; i++) {
        if (p[i]==-1) {
            p[i]=*s.begin();
            s.erase(s.begin());
        }
        //cout << p[i] << " ";
    }
    //cout << "\n";
    return p;
}
