#include<iostream>
using namespace std;
long long i,j,c,t,k,n,ok,cnt,f,s[3001],st[3001],g,all,now,aft[5000],bef[5000],ans[5000],m[5000],p,d[5000],fl[5000][5000];
string ss;
void fnd(int cc)
{
    int l,h;
    if(cnt==k&&ok==1)return;
    if(cc==j+1){
//        for(l=1;l<=j;l++){
//			cout<<st[l];
//		}
//		cout<<endl;
        cnt=0;ok=0;
        for(l=1;l<=j;l++){
            f=1;
            for(h=1;h<=n;h++){
                if(h+l-1>j){
					cnt+=h-1;
					f=0;
					break;
				}
                if(st[l+h-1]!=s[h])f=0;
                if(st[l+h-1]>s[h]){
					cnt+=h-1;
					break;
				}
                if(st[l+h-1]<s[h]){
					cnt+=j-l+1;
					break;
				}
				if(h==n){
					cnt+=n-1;
					ok=1;
				}
            }
//            cout<<cnt<<" ";
            if(f==1)ok=1;
            if(cnt>k)break;
        }
//        cout<<endl<<j<<" "<<cnt<<" "<<ok<<endl;
        return;
    }
    if(cnt==k&&ok==1)return;
    st[cc]=0;
    fnd(cc+1);
    if(cnt==k&&ok==1)return;
    st[cc]=1;
    fnd(cc+1);
    return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    cin>>c>>t;
    if(c>=4&&c<=6){
        for(i=1;i<=t;i++){
		    cin>>n>>k;
            cin>>ss;
            all=(1+n)*n/2-1;
            if(all>k){
                cout<<"Impossible"<<endl;
                continue;
            }
            k=k-all;
            cnt=n;
            d[1]=n-1;fl[0][1]=0;
            for(j=2;j<=n;j++){
                d[j]=(j-1)*j/2;
                fl[0][j]=0;
            }
            for(j=1;j<=k;j++){
                m[j]=9999999999;
                for(g=1;g<=n;g++){
                    if(j-d[g]>=0){
                        p=j-d[g];
                        if(m[p]+g<m[j]){
                            m[j]=m[p]+g;
                            bef[j]=p;
                            aft[p]=j;
                            ans[j]=g;
                        }
                    }
                }
                for(g=1;g<=n;g++){
					fl[j][g]=fl[bef[j]][g];
				}
                g=ans[j];
                fl[j][g]++;
               
//                cout<<bef[j]<<" "<<m[j]<<endl;
            }
			for(j=1;j<=n;j++)cout<<"0";
            for(j=1;j<=fl[k][1];j++)cout<<"0";
            for(j=2;j<=n;j++){
				for(g=1;g<=fl[k][j];g++){
					cout<<1;
					for(int sl=1;sl<j;sl++){
						cout<<0;
					}
				}
			}
/*            now=k;
            while(now>0){
				aft[bef[now]]=now;
				now=bef[now];
			}
            now=0;
            while(now<k){
//            cout<<"="<<now<<" "<<k<<"+"<<endl;
                if(ans[now]==1)cout<<"0";
                else{
                    cout<<1;
                    for(j=1;j<ans[now];j++)cout<<"0";
                }
                now=aft[now];
            }
*/
            cout<<endl;
        }
        return 0;
    }
    
//    if(c==1){
        for(i=1;i<=t;i++){
            cin>>n>>k;
            cin>>ss;
//            cout<<ss<<endl;
            for(j=0;j<n;j++){
                s[j+1]=ss[j]-'0';
            }
            for(j=n;j<=15;j++){
				ok=0;cnt=0;
                fnd(1);
                if(ok==1&&cnt==k)break;
            }
            if(ok==1&&cnt==k){
                for(g=1;g<=j;g++){
                    cout<<st[g];
                }
                cout<<endl;
            }
            else{
                cout<<"Impossible"<<endl;
            }
        }
 //   }
    return 0;
}
