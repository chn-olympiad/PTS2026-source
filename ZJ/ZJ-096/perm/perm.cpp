#include<bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>

using namespace std;
int C,lg[300004],cnt=0;
void init(int c,int t){
    C=c;
    for(int i=2;i<=200000;i++)
        lg[i]= lg[i/2]+1;

    return ;
}
int get(int l,int r){
    if(l==r)return l;
    int mid= (l+r)>>1;
    cnt++;
    if(query(l,mid))return get(l,mid);
    else return get(mid+1,r);
}
std::vector<int> perm(int n){
    
    if(C==9 || C==10){std::vector<int>vec(n),ans(n),flag(n);
        vec[0] = 1;
        for(int i=1;i<n;i++)
            vec[i] = query(0,i);
        for(int i=1;i<n;i++){
            if(vec[i] !=vec[i-1]){
                ans[i] = vec[i-1];
                flag[vec[i-1]] =-1;
                // -1 means put on
                for(int  j = vec[i-1] + 1;j<vec[i];j++)
                    flag[j] = 1;
                    // qian mian
            }
        }
        int pos = 1;
        while(pos < n && flag[pos]!=-1 ) pos++;
        for(int i=0;i<n;i++){
            if(ans[i] ==0 && i) ans[i] = pos,pos++;
            while(pos < n && flag[pos]!=1 ) pos++;
        }
        pos=1;
        while(pos < n && flag[pos]!=0 ) pos++;
        for(int i=0;i<n;i++){
            if(ans[i] ==0 && i) ans[i] = pos,pos++;
            while(pos < n && flag[pos]!=0) pos++;
        }
        return ans;
    }
    if(C==11 || C==12){
        std::vector<int>ans(n);
        int pos = get(0,n-1);
        //找到 0～n-1中的 0
        int l=pos ,r=pos;
        //cout<<cnt<<endl;/* */
        int las=1;
        ans[pos] =0;
        while(l>0 && r<n-1){
            int tmp ;
            if(query(l-1,r)!=las) ans[--l]= las;
            else ans[++r] = las;
            las ++;
        }
        if(l==0){
            while(r!=n-1){
                ans[++r] = las;
                las++;
            }
        }
        if(r==n-1){
            while(l!=0){
                ans[--l] = las;
                las++ ;
            }
        }
        //for(int i=0;i<n;i++){
        //    cout<<ans[i]<<" ";
        //}puts("");
        return ans;
    }
    if(C==13 || C==14 || (C<=8 &&C>=4 || C==0) ){
    std::vector<int>ans(n);
    std::set<pii>q;
    cnt=0;
    int pos = get(0,n-1);
    //cout<<pos<<endl;
    ans[pos] =0;
    int l=pos,r=pos,las=1;
    for(int i=1;i<n;i++){
        
        if(las > i){
            //cout<<i<<endl;
            for(pii tmp:q){
                if(tmp.second != i){
                    ans[tmp.first] = i;
                    q.erase(tmp);
                    break;       
                }
            }
            continue;
        }
        //cout<<i<<" "<<l<<" "<<r<<" "<<query(l,r)<<endl;
        if(r== n-1 || l!= 0 && query(0,r)!=las) {
            int t = l;
            for(int j=lg[l];j>=0;j--){
                if(t-(1<<j)<0)continue;
                if(query(t-(1<<j),r)==las)
                    t-=(1<<j),cnt++;
            }

            las= query(t-1,r);
            for(int j=t;j<l;j++)
                q.insert({j,las});
            l = t -1 ;

            ans[l] = i;
            cnt++;
        }
        else{
            int t = r;
            //cout<<lg[84]<<endl;/*  */
            for(int j=lg[n-r-1];j>=0;j--){
              //  cout<<t+(1<<j)<<endl;
                if(t+(1<<j)>=n)continue;
                if(query(l,t+(1<<j))==las)
                    t+=(1<<j),cnt++;
            }las= query(l,t+1);
            //cout<<t<<endl;
            for(int j=r+1;j<=t;j++)
                q.insert({j,las});
            //cout<<i<<" "<<t<<endl;
            r = t +1;
            ans[r]  = i;
            cnt++;
        }

    }
    //cout<<cnt<<endl;
    //for(int i=0;i<n;i++){
    //    cout<<ans[i]<<" ";
    //}
    //cout<<cnt<<endl;
    return ans;/*  */

    }
    std::vector<int>ans(n);
    std::set<pii>q;
    cnt=0;
    int pos = get(0,n-1);
    //cout<<pos<<endl;
    ans[pos] =0;
    int l=pos,r=pos,las=1;
    for(int i=1;i<n;i++){
        
        if(las > i){
            //cout<<i<<endl;
            for(pii tmp:q){
                if(tmp.second != i){
                    ans[tmp.first] = i;
                    q.erase(tmp);
                    break;       
                }
            }
            continue;
        }
        //cout<<i<<" "<<l<<" "<<r<<" "<<query(l,r)<<endl;
        if(r== n-1 || l!= 0 && query(0,r)!=las) {
            int t = l;
            for(int j=min(lg[l],4);j>=0;j--){
                if(t-(1<<j)<0)continue;
                if(query(t-(1<<j),r)==las)
                    t-=(1<<j),cnt++;
            }
            las= query(t-1,r);
            for(int j=t;j<l;j++)
                q.insert({j,las});
            l = t -1 ;

            ans[l] = i;
            cnt++;
        }
        else{
            int t = r;
            //cout<<lg[84]<<endl;/*  */
            for(int j=min(lg[n-r-1],4);j>=0;j--){
              //  cout<<t+(1<<j)<<endl;
                if(t+(1<<j)>=n)continue;
                if(query(l,t+(1<<j))==las)
                    t+=(1<<j),cnt++;
            }las= query(l,t+1);
            //cout<<t<<endl;
            for(int j=r+1;j<=t;j++)
                q.insert({j,las});
            //cout<<i<<" "<<t<<endl;
            r = t +1;
            ans[r]  = i;
            cnt++;
        }
    }
    //cout<<cnt<<endl;
    //for(int i=0;i<n;i++){
    //    cout<<ans[i]<<" ";
    //}
    //cout<<cnt<<endl;
    return ans;
  
}
