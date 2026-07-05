#include "perm.h"
void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
    std::vector<int>p(n,-1);
    std::set<int> s,id;
    for (int i=0; i<n; i++) {
        s.insert(i);
        id.insert(i);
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
    p[l]=0,s.erase(0),id.erase(l);
    for (int i=1; i<n && (l!=0 || r!=n-1); ) {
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
            p[ql]=i,s.erase(i),id.erase(ql);
            int o=query(ql,r);
            for (int k=i+1; k<o && id.size(); k++) {
                auto it=id.upper_bound(ql);
                if (it!=id.end() && *it<r) {
                        if (p[*it]!=-1) {
                        //cout << *it << " " << "Yes\n";
                    }
                    p[*it]=k,s.erase(k);
                    //cout << *it << " ";
                    id.erase(it);
                } else {
                    break;
                }
            }
            //cout << "\n";
            l=ql;
            i=o;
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
            p[ql]=i,s.erase(i),id.erase(ql);
            int o=query(l,ql);
            for (int k=i+1; k<o && id.size(); k++) {
                auto it=id.upper_bound(l);
                if (it!=id.end() && *it<ql) {
                    p[*it]=k,s.erase(k);
                    //cout << *it << " ";
                    id.erase(it);
                } else {
                    break;
                }
            }
            r=ql;
            i=o;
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
