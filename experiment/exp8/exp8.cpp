#include<bits/stdc++.h>
using namespace std;



class monomial{
public:
    double c;//coefficient
    int e;//exponent
    double calc(double x){
        return c * pow(x, e);
    }
};//单项式类

monomial operator+(const monomial &a, const monomial &b){
    assert(a.e == b.e);
    return {a.c + b.c, a.e};
}//单项式加法


class compare{
    public:
    bool operator()(const monomial &a, const monomial &b){
        return a.e > b.e;
    }
};//单项式指数比较

class polynomial{
    public:
    polynomial(){
    }
    vector<monomial> p;
    //int n = 0;
    void removezero(){
        vector<monomial> q;
        for (auto &x : p){
            if (x.c != 0) q.push_back(x);
        }
        p = q;
    }//删除0系数单项式

    void initialize(){
        double tempc;
        int tempe;
        int tempn;
        cout << "输入项数和ce对:\n";
        cin >> tempn;
        p.clear();
        for(int i = 1; i <= tempn; i++){
            cin >> tempc >> tempe;
            p.push_back({tempc, tempe});
        }
        removezero();
        sort(p.begin(), p.end(), compare());
    }//读取多项式
    void print(){
        //cout << p.size() << ", ";
        for(auto x : p){
            if(x.c < 0){
                printf("-%.2lfx^%d", -x.c, x.e);
            }
            else{
                printf("+%.2lfx^%d", x.c, x.e);
            }
            if(x.e == 1){
                printf("\b\b  \b\b");
            }
            if(x.e == 0){
                printf("\b\b\b   \b\b\b");
        }
        }
        if(!p.size()){
            cout << '0';
        }
        cout << endl;
    }//打印多项式

    double calc(double x){
        double ans = 0;
        for(auto mono : p){
            ans += mono.calc(x);
        }
        return ans;
    }//计算x处的值
};

polynomial operator+(const polynomial &a, const polynomial &b){
    polynomial c;
    int pt1 = 0, pt2 = 0;
    while(pt1 < a.p.size() && pt2 < b.p.size()){
        if(a.p[pt1].e > b.p[pt2].e){
            c.p.push_back(a.p[pt1++]);
        }
        else if(a.p[pt1].e < b.p[pt2].e){
            c.p.push_back(b.p[pt2++]);
        }
        else{
            c.p.push_back(a.p[pt1++] + b.p[pt2++]);
        }
    }
    while(pt1 < a.p.size()){
        c.p.push_back(a.p[pt1++]);
    }
    while(pt2 < b.p.size()){
        c.p.push_back(b.p[pt2++]);
    }
    c.removezero();
    sort(c.p.begin(), c.p.end(), compare());
    return c;
}//多项式加法

polynomial operator-(const polynomial &a){
    polynomial temp;
    for(auto x : a.p){
        temp.p.push_back({-x.c, x.e});
    }
    return temp;
}//负号

polynomial operator-(const polynomial &a, const polynomial &b){
    return a + (-b);
}//多项式减法

int main(){
    vector<polynomial> F;
    F.assign(1, polynomial());
    int mode;
    cout << "0新建多项式, 1多项式加法, 2多项式减法, 3多项式求值\n"
        << "F[0]是返回值\n";
    while(cin >> mode){
        if(mode == 0){
            F.push_back(polynomial());
            F[F.size() - 1].initialize();
        }
        else if(mode == 1){
            cout << "输入序号:\n";
            int a, b;
            cin >> a >> b;
            F[0] = F[a] + F[b];
        }
        else if(mode == 2){
            cout << "输入序号:\n";
            int a, b;
            cin >> a >> b;
            F[0] = F[a] - F[b];
        }
        else if(mode == 3){
            cout << "输入序号i,自变量x:\n";
            double x;
            int i;
            cin >> i >> x;
            printf("F[%d](%.2lf)=", i, x);
            cout << F[i].calc(x) << endl;
        }
        else{}
        for(int i = 0; i < F.size(); i++){
            printf("F[%d] =", i);
            F[i].print();
        }
        cout << "\n0新建多项式, 1多项式加法, 2多项式减法, 3多项式求值\n";
    }
    return 0;
}