#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int a[30010],b[30010],cnt=0,it=0;
vector<int>p;
unordered_map<int,int>mp;
void init(int c, int t){
    return;
}
std::vector<int> perm(int n){
    p.clear(),cnt=0,it=0;
    for(int i=0;i<n;i++) a[i]=b[i]=0;
    if(query(1,n-1)!=0){
        for(int i=1;i<n;i++){
            if(query(0,i)!=0){
                it=i;
                break;
            }
        }
    }else it=0;
    if(query(1,n-1)==0){
        mp.clear();
        b[0]=0;
        mp[0]++;
        for(int i=1;i<n-1;i++){
            a[i]=query(0,i);
            if(a[i]!=a[i-1]&&i!=1&&!mp[a[i-1]]) b[i]=a[i-1],mp[a[i-1]]++;
        }
        b[n-1]=query(0,n-2);
        mp[b[n-1]]++;
        for(int i=1;i<n-1;i++){
            if(b[i]==0){
                for(int j=0;j<n;j++)
                    if(!mp[j]){
                        b[i]=j;
                        mp[j]++;
                        break;
                    }
            }
        }
        for(int i=0;i<n;i++) p.push_back(b[i]);
        return p;
    }else{
        for(int i=1;i<n-1;i++) a[cnt]=query(i,n-1),cnt++;
        for(int i=1;i<n-1;i++) a[cnt]=query(0,i),cnt++;
        int tot=unique(a,a+cnt)-a;
        for(int i=0;i<tot;i++) p.push_back(a[i]);
        if(p.size()==n) return p;
        else{
            mp.clear();
            p.clear();
            for(int i=0;i<n;i++) a[i]=b[i]=0;
            b[it]=0;
            mp[0]++;
            b[0]=query(1,n-1);
            mp[b[0]]++;
            b[n-1]=query(0,n-2);
            mp[b[n-1]]++;
            for(int i=it+1;i<n-1;i++){
                a[i]=query(it,i);
                if(a[i]!=a[i-1]&&i!=1&&!mp[a[i-1]]) b[i]=a[i-1],mp[a[i-1]]++;
            }
            for(int i=it;i>0;i--){
                a[i]=query(i,it);
                if(a[i]!=a[i+1]&&i!=1&&!mp[a[i+1]]) b[i]=a[i+1],mp[a[i+1]]++;
            }
            for(int i=it;i>0;i--){
                if(b[i]==0&&i!=it){
                    if(a[i+1]<=a[i]){
                        for(int j=0;j<n-1;j++)
                            if(!mp[j]){
                                b[i]=j;
                                mp[j]++;
                                break;
                            }
                    }else{
                        for(int j=n-1;j>0;j--)
                            if(!mp[j]){
                                b[i]=j;
                                mp[j]++;
                                break;
                            }
                    }
                }
            }
            for(int i=it+1;i<n-1;i++){
                if(b[i]==0&&i!=it){
                    if(a[i-1]>a[i]){
                        for(int j=0;j<n-1;j++)
                            if(!mp[j]){
                                b[i]=j;
                                mp[j]++;
                                break;
                            }
                    }else{
                        for(int j=n-1;j>0;j--)
                            if(!mp[j]){
                                b[i]=j;
                                mp[j]++;
                                break;
                            }
                    }
                }
            }
            for(int i=0;i<n;i++) cout<<b[i]<<" ";
            cout<<endl;
            for(int i=0;i<n;i++) p.push_back(b[i]);
            return p;
        }
    }
}
