#include <bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>
#define fir first
#define sec second
#define P(x,y) make_pair(x,y)
using namespace std;

const int maxn=3e4+5;

/*
int N,Cc,Tt,cntt,a[maxn],t[maxn];
inline int query(int l,int r){
    if (l>r) assert(0);
    cntt++; //cout<<l<<" "<<r<<endl;
    for (int i=l;i<=r;i++) t[a[i]]=1;
    for (int i=0;i<=N;i++){
        if (!t[i]){
            for (int j=l;j<=r;j++) t[a[j]]=0;
            return i;
        }
    }
}
int t1[maxn],t2[maxn];
inline bool check(vector<int> res){
    for (int i=0;i<N;i++){
        int m1=0,m2=0;
        for (int j=i;j<N;j++){
            t1[a[j]]=true,t2[res[j]]=true;
            while (t1[m1]) m1++;
            while (t2[m2]) m2++;
            if(m1!=m2) return false;
        }
        for (int j=0;j<N;j++) t1[a[j]]=t2[res[j]]=false;
    }
    return true;
}
*/

int C,n0;
map <pii,int> visq,resq;
inline int ask(int l,int r){
    if (visq[P(l,r)]) return resq[P(l,r)];
    visq[P(l,r)]=true;
    return resq[P(l,r)]=query(l,r);
}


void init(int c,int t){
    C=c;
}

vector<int> perm(int n){
    n0=n;
    visq.clear(),resq.clear();

    visq[P(0,n-1)]=1,resq[P(0,n-1)]=n;

    vector<int> res; res.clear();
    for (int i=1;i<=n;i++) res.push_back(-1);

    int nl=0,nr=0,mex=1;
    if (C==9 || C==10){
        nl=nr=0;
    }else{
        int l=0,r=n-1;
        while (l<=r){
            int mid=(l+r)>>1;
            if (ask(0,mid)==0) l=mid+1;
            else r=mid-1;
        }
        nl=nr=l;
    }

    vector<pii> tag; tag.clear();

    res[nl]=0;
    if (C==11 || C==12){
        for (int i=1;i<n;i++){
            if (nl>0){
                if (ask(nl-1,nr)>i){
                    res[--nl]=i;
                }else{
                    res[++nr]=i;
                }
            }else{
                if (ask(nl,nr+1)>i){
                    res[++nr]=i;
                }else{
                    res[--nl]=i;
                }
            }
        }
        return res;
    }
    for (int i=1;i<n;i++){
        if (mex>i){
            tag.push_back(P(nl,i));
            tag.push_back(P(nr+1,-i));
            continue;
        }
        if (ask(0,nr)>i){
            while (true){
                nl--;
                int cur=ask(nl,nr);
                if (cur>i){
                    mex=cur;
                    res[nl]=i;
                    break;
                }
            }
        }else{
            while (true){
                nr++;
                int cur=ask(0,nr);
                if (cur>i){
                    mex=ask(nl,nr);
                    res[nr]=i;
                    break;
                }
            }
        }
    }

    sort(tag.begin(),tag.end());

    set<int> st; st.clear();
    int pt=0;
    for (int i=0;i<n;i++){
        while (pt<tag.size() && tag[pt].fir==i){
            if (tag[pt].sec>0){
                st.insert(tag[pt].sec);
            }else{
                if (st.find(-tag[pt].sec)==st.end()){

                }else{
                    st.erase(-tag[pt].sec);
                }
            }
            pt++;
        }
        if (res[i]==-1){
            int val=*st.begin();
            st.erase(val);
            res[i]=val;
        }
    }


    return res;
}

/*
int main(){
    freopen("data.in","r",stdin);

    cin>>Cc>>Tt;
    init(Cc,Tt);

    while (Tt--){
        cin>>N;
        for (int i=0;i<N;i++) cin>>a[i];
        //for (int i=0;i<N;i++) cout<<a[i]<<" ";
        //cout<<'\n';

        cntt=0;
        vector<int> res=perm(N);
        //for (int i=0;i<N;i++) cout<<res[i]<<" ";
        //cout<<'\n';

        if (check(res)) printf("Correct.\n");
        else printf("Wrong.\n");

        printf("# %d\n",cntt);
    }

    return 0;
}
*/
