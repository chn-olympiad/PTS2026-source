#include "perm.h"
#include<vector>
#include<iostream>
using namespace std;
int C;
void init(int c, int t)
{
	C=c;
    return;
}
std::vector<int> perm(int n)
{
vector<int>ans;
    int i,j,r,l,gs,ok,q,cnt,bef,bq;//,ans[30010];
    for(i=0;i<n;i++){
        ans.push_back(-1);
    }
    for(i=0;i<n;i++){
        q=query(i,i);
        if(q==1){
            l=i;r=i;ans[i]=0;
            bq=1;bef=1;break;
        }
    }
    if(C==11||C==12){
        for(i=1;i<n;i++){
            if(l>0){
                q=query(l-1,r);
            }
            else{
                r++;ans[r]=i;
                continue;
            }
            if(q==i+1){
                ans[l-1]=i;
                l--;
            }
            else{
                ans[r+1]=i;
                r++;
            }
        }
	}
    /*
    for(i=0;i<n;i++){
		cout<<ans[i]<<" ";
	}
	cout<<endl;
	*/
//    ans.push_back(-1);
    //bef:the before number
    while(l>0||r<n-1){
        ok=0;
        for(i=l-1;i>=0;i--){
            q=query(i,r);
            if(q!=bq){
                ans[i]=bef;
                gs=q-1-bef-1+1;
                j=i+1;cnt=0;
                while(j<r&&cnt<gs){
                    if(ans[j]==-1){
                        cnt++;
                        ans[j]=cnt+bef;
                    }
                    j++;
                }
                bq=q;l=i;ok=1;bef=bq;
                break;
            }
        }
        if(ok==1)continue;
        for(i=r+1;i<n;i++){
            q=query(l,i);
            if(q!=bq){
                ans[i]=bef;
                gs=q-1-bef-1+1;
                j=l+1;cnt=0;
                while(j<i&&cnt<gs){
                    if(ans[j]==-1){
                        cnt++;
                        ans[j]=cnt+bef;
                    }
                    j++;
                }
                bq=q;r=i;ok=1;bef=bq;
                break;
            }
        }
    }
    /*
    cout<<l<<" "<<r<<" "<<endl;
    for(i=0;i<n;i++){
		cout<<ans[i]<<" ";
	}
	cout<<endl;
	*/
    return ans;
}
