#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
int op,p[N];
vector<int>vis;
int query(int l, int r){
    cout<<l<<' '<<r<<endl;
    int x;cin>>x;
    return x;
}
std::vector<int> perm(int n){
    vis.clear();
    for(int i=1;i<=n;i++)
    p[i]=0,vis.push_back(0);
    if(op>=9&&op<=10){
        int pre=0,id=1;
        for(int i=1;i<=n;i++){
            int x=query(0,i-1);
            if(x!=pre){
                vis[i-1]=pre;
                p[i]=1;pre++;
            }
            while(pre<x){
                if(p[id])id++;
                else {
                    vis[id-1]=pre;
                    p[id]=1;pre++;
                }
            }
        }
        return vis;
    }
    int l=1,r=n;
    int mid,ans;
    while(l<=r){
        mid=(l+r)/2;
        if(query(0,mid-1)>0)ans=mid,r=mid-1;
        else l=mid+1;
    }
    l=ans;r=ans;
    vis[ans-1]=0;
    if(op>=11&&op<=12){
        int pre=1;
        while(l!=1||r!=n){
            if(l!=1&&query(l-2,r-1)!=pre){
                vis[l-2]=pre;
                pre++;l--;
            }
            else {
                vis[r]=pre;
                pre++;r++;
            }
        }
        return vis;
    }
    int pre=1;
    set<int>st;
    for(int i=1;i<=n;i++)
    st.insert(i);
    st.erase(ans);
    while(l!=1||r!=n){
        cout<<"check: "<<l<<' '<<r<<endl;
        if(query(0,r-1)!=pre){
            int vl=1,vr=l-1;
            while(vl<=vr){
                mid=(vl+vr)/2;
                if(query(mid-1,r-1)!=pre)ans=mid,vl=mid+1;
                else vr=mid-1;
            }
            vis[ans-1]=pre;l=ans;
            st.erase(l);pre++;
            int x=query(ans-1,r-1);
            while(pre!=x){
                vis[(*st.lower_bound(l))-1]=pre;
                st.erase(*st.lower_bound(l));
                pre++;
            }
        }
        if(query(l-1,n-1)!=pre){
            int vl=r+1,vr=n;
            while(vl<=vr){
                mid=(vl+vr)/2;
                if(query(l-1,mid-1)!=pre)ans=mid,vr=mid-1;
                else vl=mid+1;
            }
            vis[ans-1]=pre;r=ans;
            st.erase(r);pre++;
            int x=query(l-1,ans-1);
            while(pre!=x){
                vis[(*st.lower_bound(l))-1]=pre;
                st.erase(*st.lower_bound(l));
                pre++;
            }
        }
    }
    return vis;
}
void init(int c, int t){
    op=c;
}
int main(){
    int c,t;
    cin>>c>>t;
    init(c,t);
    while(t--){
        int n;cin>>n;
        perm(n);
        for(int i=0;i<n;i++)
        cout<<vis[i]<<' ';
        cout<<endl;
    }
    return 0;
}
