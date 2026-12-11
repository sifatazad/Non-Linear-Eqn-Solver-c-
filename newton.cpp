#include<bits/stdc++.h>
#define h 1e-6
#define TOLERANCE 1e-8
using namespace std;

static stack<string> st;
static queue<string> qu;

static void remove_space(string &s) {
    s.erase(ranges::remove(s,' ').begin(),s.end());
}

static string double_to_string(const double &x) {
    ostringstream oss;
    oss<< fixed<< setprecision(16) <<x;
    return oss.str();
}

static string pre_string(string s) {
    int n= static_cast<int>(s.size());
    const int pos= static_cast<int>(s.find('='));

    string sub= s.substr(pos+1,n-pos-1);
    sub.insert(0,"-(");
    sub.insert(static_cast<int>(sub.size()),")");
    // cout<<sub<<endl;
    s.replace(pos+1,n-1-pos,"0");
    s.insert(pos,sub);

    return s;
}

static string make_f(const string &s) {
    const int pos= static_cast<int> (s.find('='));
    return s.substr(0,pos);
}

static vector<string> make_function(vector<string> func) {
    const int n= static_cast<int>(func.size());

    for (int i=0; i<n; i++) {
        func[i]= make_f(func[i]);
    }

    return func;
}

static string put_bracket(string s) {
    const int n= static_cast<int>(s.size());
    for (int i=0; i<n; i++) {
        string str= "x["+ to_string(i)+ "]";
        const int l= static_cast<int>(str.size());
        for (int j=0; j<=static_cast<int>(s.size())-l; j++) {
            if (s.substr(j,l)==str) {
                s.insert(j,"(");
                s.insert(j+l+1,")");
                j+= l+1;
            }
        }
    }
    return s;
}

static void make_lower_case(string &s) {
    int n= static_cast<int>(s.length());
    for (int i=0; i<n; i++) {
        if (s[i]>=65 && s[i]<=90) {
            s[i]+=32;
        }
    }
}

static bool is_valid(const string &s) {
    int n=static_cast<int>(s.length());
    int first=0, second=0, third=0;

    for (int i=0; i<n; i++) {
        if (s[i]=='(') {
            first++;
        }
        else if (s[i]=='{') {
            second++;
        }
        else if (s[i]=='[') {
            third++;
        }
        else if (s[i]==')') {
            first--;
        }
        else if (s[i]=='}') {
            second--;
        }
        else if (s[i]==']') {
            third--;
        }
        if (first<0 || second<0 || third<0) {
            ostringstream oss;
            oss<<"Syntax Error!\nBracket mismatch at index: "<<(i+1)<<endl;;
            throw runtime_error(oss.str());
        }
    }
    if (first>0 || second>0 || third>0) {
        ostringstream oss;
        oss<<"Syntax Error!\nExtra "<<first+second+third<<" opening Bracket used."<<endl;
        throw runtime_error(oss.str());
    }

    int mod=0;
    for (int i=0; i<n; i++) {
        if (s[i]=='|')
            mod++;
    }
    if (mod%2) {
        ostringstream oss;
        oss<<"Syntax Error!\nExtra Modulus (|) used."<<endl;
        throw runtime_error(oss.str());
    }
    return true;
}

static bool is_problem(const char &c) {
    if (c=='+' || c=='-' || c=='*' || c=='/' || c=='%' ||
        c=='^'|| c=='(' || c=='{' || c=='[')
        return true;
    return false;
}

static bool is_digit(const char ch) {
    if (ch>=48 && ch<=57)
        return true;
    return false;
}

static bool is_number(const string &s) {
    if (s[0]=='.' || is_digit(s[0]))
        return true;
    return false;
}

static bool is_opening_bracket(const string &s) {
    return (s=="(" || s=="{" || s=="[");
}

static bool is_closing_bracket(const string &s) {
    return (s==")" || s=="}" || s=="]");
}

static int get_level(const string &s) {
    if (s=="(" || s==")" || s=="{" || s=="}" || s=="[" || s=="]") {
        return 1;
    }
    if(s=="log" || s=="sin" || s=="cos" || s=="tan" || s=="sqrt" || s=="abs") {
        return 2;
    }
    if (s=="u-" || s=="^") {
        return 3;
    }
    if (s=="*" || s=="/" || s=="%") {
        return 4;
    }
    if (s=="+" || s=="-") {
        return 5;
    }
    return 0;
}

static string pre_process(string s) {
    for (int i=0; i<static_cast<int>(s.length()); i++) {
        if (i!=0 && is_opening_bracket(string(1,s[i]))) {
            if (is_digit(s[i-1])) {
                s.insert(i,"*");
                i++;
            }
        }
    }

    for (int i=0; i<static_cast<int>(s.length()); i++) {
        string s3=s.substr(i,3);
        if (i!=0 && (s3=="sin" || s3=="cos" || s3=="tan" || s3=="log")) {
            if (is_digit(s[i-1])) {
                s.insert(i,"*");
                i+=4;
            }
        }
    }

    for (int i=0; i<static_cast<int>(s.length()); i++) {
        string s4=s.substr(i,4);
        if (i!=0 && s4=="sqrt") {
            if (is_digit(s[i-1])) {
                s.insert(i,"*");
                i+=5;
            }
        }
    }

    string ans;
    int n= static_cast<int>(s.length());
    for (int i=0; i<n; i++) {
        if (s[i]=='|') {
            bool is_opening=false;
            if (ans.empty()) {
                is_opening=true;
            }
            else {
                char last=ans.back();
                if (is_problem(last)) {
                    is_opening=true;
                }
            }
            if (is_opening) {
                ans.push_back('a');
                ans.push_back('b');
                ans.push_back('s');
                ans.push_back('(');
            }
            else {
                ans.push_back(')');
            }
        }
        else {
            ans.push_back(s[i]);
        }
    }

    s=ans;
    // cout<<s<<endl;
    return s;
}

static void postfix(const string &s) {
    int n=static_cast<int> (s.length());
    for (int i=0; i<n; i++) {
        string s3=s.substr(i,3);
        string s4=s.substr(i,4);

        if ((i==0 && s[i]=='-') || (i>0 && s[i]=='-' && is_problem(s[i-1]))) {
            while (true) {
                if (st.empty() || is_opening_bracket(st.top())) {
                    break;
                }
                int curr_level=get_level("u-");
                int top_level=get_level(st.top());
                if (curr_level>top_level) {
                    qu.emplace(st.top());
                    st.pop();
                }
                else {
                    break;
                }
            }
            st.emplace("u-");
        }
        else if (is_digit(s[i]) || s[i]=='.') {
            int idx=n;
            for (int j=i+1; j<n; j++) {
                if (s[j]!='.' && !is_digit(s[j])) {
                    idx=j;
                    break;
                }
            }
            qu.emplace(s.substr(i,idx-i));
            i=idx-1;
        }
        else if (i<n-2 && s[i]=='p' && s[i+1]=='i') {
            qu.emplace(double_to_string(M_PI));
            i++;
        }
        else if (s[i]=='e') {
            qu.emplace(double_to_string(M_E));
        }
        else if (is_closing_bracket(string(1,s[i]))) {
            if (s[i]==')') {
                while (true) {
                    if (st.top()=="(") {
                        st.pop();
                        break;
                    }
                    qu.emplace(st.top());
                    st.pop();
                }
            }
            else if (s[i]=='}') {
                while (true) {
                    if (st.top()=="{") {
                        st.pop();
                        break;
                    }
                    qu.emplace(st.top());
                    st.pop();
                }
            }
            else if (s[i]==']') {
                while (true) {
                    if (st.top()=="[") {
                        st.pop();
                        break;
                    }
                    qu.emplace(st.top());
                    st.pop();
                }
            }
        }
        else if (s3=="sin" || s3=="cos" || s3=="tan" || s3=="log" || s3=="abs") {
            st.emplace(s3);
            i+=2;
        }
        else if (s4=="sqrt") {
            st.emplace(s4);
            i+=3;
        }
        else if (s[i]=='^') {
            while (true) {
                if (st.empty() || is_opening_bracket(st.top())) {
                    break;
                }
                int curr_level=get_level("^");
                int top_level=get_level(st.top());
                if (curr_level>top_level) {
                    qu.emplace(st.top());
                    st.pop();
                }
                else
                    break;
            }
            st.emplace("^");
        }
        else {
            while (true) {
                if (st.empty() || is_opening_bracket(st.top())) {
                    break;
                }
                int curr_level=get_level(string(1,s[i]));
                int top_level=get_level(st.top());
                if (curr_level>=top_level) {
                    qu.emplace(st.top());
                    st.pop();
                }
                else
                    break;
            }
            st.emplace(1,s[i]);
        }
    }
    while (true) {
        if (st.empty()) {
            break;
        }
        qu.emplace(st.top());
        st.pop();
    }
}

static double calculate(string s) {
    make_lower_case(s);
    remove_space(s);
    if(is_valid(s)) {
        s= pre_process(s);
        postfix(s);
        while (true) {
            if (qu.empty()) {
                break;
            }
            if (is_number(qu.front())) {
                st.emplace(qu.front());
                qu.pop();
            }
            else {
                const string op=qu.front();
                qu.pop();
                if (op=="sin") {
                    double v=sin(stod(st.top()));
                    st.pop();
                    st.emplace(double_to_string(v));
                }
                else if (op=="cos") {
                    double v=cos(stod(st.top()));
                    st.pop();
                    st.emplace(double_to_string(v));
                }
                else if (op=="tan") {
                    double cnfm=stod(st.top());
                    if (abs(cnfm-M_PI/2)<10e-9) {
                        throw runtime_error("Math Error!\n"
                               "Input angle of tan() is very close to pi/2\n");
                    }
                    double v=tan(cnfm);
                    st.pop();
                    st.emplace(double_to_string(v));
                }
                else if (op=="log") {
                    double cnfm=stod(st.top());
                    if (abs(cnfm)<10e-9) {
                        throw runtime_error("Math Error!\n"
                        "The number of natural logarithm is very close to 0.\n");
                    }
                    else if (cnfm<0) {
                        throw runtime_error("Math Error!\n"
                        "The number of natural logarithm is less than 0.\n");
                    }
                    double v=log(cnfm);
                    st.pop();
                    st.emplace(double_to_string(v));
                }
                else if (op=="sqrt") {
                    double cnfm=stod(st.top());
                    if (cnfm<0) {
                        throw runtime_error("Math Error!\n"
                        "The number inside square root is less than 0.\n");
                    }
                    double v=sqrt(cnfm);
                    st.pop();
                    st.emplace(double_to_string(v));
                }
                else if (op=="abs") {
                    double v=abs(stod(st.top()));
                    st.pop();
                    st.emplace(double_to_string(v));
                }
                else if (op=="u-") {
                    double v=-stod(st.top());
                    st.pop();
                    st.emplace(double_to_string(v));
                }
                else {
                    double b= stod(st.top());
                    st.pop();
                    double a= stod(st.top());
                    st.pop();
                    if (op=="+") {
                        st.emplace(double_to_string(a+b));
                    }
                    else if (op=="-") {
                        st.emplace(double_to_string(a-b));
                    }
                    else if (op=="*") {
                        st.emplace(double_to_string(a*b));
                    }
                    else if (op=="/") {
                        if (abs(b)<10e-9) {
                            throw runtime_error("Math Error!\n"
                            "The denominator is very close or equals to 0.\n");
                        }
                        st.emplace(double_to_string(a/b));
                    }
                    else if (op=="%") {
                        if (abs(b)<10e-9) {
                            throw runtime_error("Math Error!\n"
                            "The denominator is very close or equals to 0.\n");
                        }
                        st.emplace(double_to_string(fmod(a,b)));
                    }
                    else if (op=="^") {
                        if (abs(a)<10e-9 && abs(b)<10e-9) {
                            throw runtime_error("Math Error!\n"
                            "Indeterminate form (0^0).\n");
                        }
                        if (abs(a)<10e-9 && b<0) {
                            throw runtime_error("Math Error!\n"
                            "Indeterminate form (Division by zero) (1/0^n).\n");
                        }
                        st.emplace(double_to_string(pow(a,b)));
                    }
                }
            }
        }
    }

    double val= stod(st.top());
    st.pop();
    return val;
}

static vector<double> lu_decomposition_without_file(vector<vector<double>> matrix) {
    const int n= static_cast<int>(matrix.size());
    vector<double>soln(n,0);

    for (int step=0; step<n-1; step++) {
        // column max
        double mx= abs(matrix[step][step]);
        int mx_idx=step;

        for (int i=step; i<n; i++) {
            if (mx<abs(matrix[i][step])) {
                mx= abs(matrix[i][step]);
                mx_idx= i;
            }
        }

        if (mx<1e-9) {
            throw std::runtime_error("Singular Matrix. No unique solution exists.\n");
        }

        // pivoting
        if (mx_idx!= step) {
            swap(matrix[step],matrix[mx_idx]);
        }

        // gaussian elimination
        for (int i=step+1; i<n; i++) {
            const double factor= matrix[i][step]/matrix[step][step];
            for(int j=step; j<n; j++) {
                if (j==step) {
                    matrix[i][j]= factor;
                }
                else {
                    matrix[i][j]+= -factor*matrix[step][j];
                }
            }
        }
    }

    vector<double>y(n,0);

    for (int i=0; i<n; i++) {
        double s=0;
        for (int j=0; j<i; j++) {
            s+=matrix[i][j]*y[j];
        }
        y[i]=matrix[i][n]-s;
    }

    for (int i=n-1; i>=0; i--) {
        double s=0;
        for (int j=n-1; j>=i+1; j--) {
            s+=matrix[i][j]*soln[j];
        }
        soln[i]=(y[i]-s)/matrix[i][i];
    }

    return soln;
}

static string put_value(string s, const vector<double> &val) {
    const int n= static_cast<int>(val.size());
    for (int i=0; i<n; i++) {
        string str= "x["+ to_string(i)+ "]";
        const int l= static_cast<int>(str.size());
        const int rep= static_cast<int>(double_to_string(val[i]).size());
        for (int j=0; j<=(static_cast<int>(s.size())-l); j++) {
            if (s.substr(j,l)==str) {
                s.replace(j,l,double_to_string(val[i]));
                j+=rep-1;
            }
        }
    }
    return s;
}

static vector<double> calculate_function(vector<string> s, const vector<double> &val) {
    const int n= static_cast<int>(s.size());
    vector<double> v;

    for (int i=0; i<n; i++) {
        s[i]= put_value(s[i],val);
        v.push_back(calculate(s[i]));
    }

    return v;
}

static double partial_differentiate(const string &s, const vector<double> &val, const int j) {
    string dummy= s;
    string check= "["+ to_string(j)+ "]";
    const int l= static_cast<int>(check.size());
    // int n= static_cast<int>(s.size());
    string ins= "+"+ double_to_string(h);
    const int li= static_cast<int>(ins.size());

    for (int i=0; i<=static_cast<int>(dummy.size())-l; i++) {
        if (dummy.substr(i,l)==check) {
            dummy.insert(i+l,ins);
            i+=l+li;
        }
    }

    dummy= put_value(dummy,val);
    // cout<<dummy<<endl;
    const double val1= calculate(dummy);

    dummy=s;
    ins= "-"+double_to_string(h);

    for (int i=0; i<=static_cast<int>(dummy.size())-l; i++) {
        if (dummy.substr(i,l)==check) {
            dummy.insert(i+l,ins);
            i+=l+li;
        }
    }
    dummy= put_value(dummy,val);
    // cout<<dummy<<endl;
    const double val2= calculate(dummy);
    // cout<<val1<<endl;
    // cout<<val2<<endl;

    return (val1-val2)/(2.0*h);
}

static vector<vector<double>> make_jacobi(const vector<string> &s, const vector<double> &val) {
    const int n= static_cast<int>(val.size());
    vector<vector<double>> jacobi(n,vector<double>(n));

    for (int i=0; i<n; i++) {
        const string &gib= s[i];
        for (int j=0; j<n; j++) {
            jacobi[i][j]= partial_differentiate(gib,val,j);
        }
    }

    return jacobi;
}

static bool satisfied(vector<double> &err) {
    for (auto &x: err) {
        if (x>TOLERANCE) {
            return false;
        }
    }
    return true;
}

static vector<vector<double>> augmented_matrix(const vector<vector<double>> &a,
    const vector<double> &b) {
    const int n= static_cast<int> (a.size());
    vector<vector<double>> aug(n, vector<double>(n+1));

    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            aug[i][j]= a[i][j];
        }
    }

    for (int i=0; i<n; i++) {
        aug[i][n]= -b[i];
    }

    return aug;
}

static vector<double> newton_raphson_solve(vector<string> s, vector<double> val) {
    const int n= static_cast<int>(val.size());
    // vector<string> s_copy=s;
    for (int i=0; i<n; i++) {
        remove_space(s[i]);
    }
    for (int i=0; i<n; i++) {
        s[i]= put_bracket(s[i]);
    }
    for (int i=0; i<n; i++) {
        s[i]= pre_string(s[i]);
    }

    s= make_function(s);
    // for (int i=0; i<n; i++) {
    //     cout<<s[i]<<endl;
    // }

    vector<double> err(n,100);
    vector<double> func_val;
    bool done= false;
    vector<vector<double>>jacobi;
    vector<vector<double>> aug;
    vector<double> soln(n);
    vector<double> delta_x;

    while (!satisfied(err)) {
        func_val= calculate_function(s,val);
        // for (int i=0; i<n; i++) {
        //     cout<<func_val[i]<<endl;
        // }
        jacobi= make_jacobi(s,val);
        aug= augmented_matrix(jacobi,func_val);

        delta_x= lu_decomposition_without_file(aug);
        for (int i=0; i<n; i++) {
            soln[i]= val[i]+ delta_x[i];
        }

        if (!done) {
            val= soln;
            done= true;
            continue;
        }

        for (int i=0; i<n; i++) {
            err[i]= abs(soln[i]-val[i]);
        }
        val= soln;

        // for (int i=0; i<n; i++) {
        //     cout<<soln[i]<<endl;
        // }
    }

    return soln;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // string s="log(-10)";
    // try {
    //     double ans=calculate(s);
    //     printf("%.4lf\n",ans);
    // }
    // catch (const exception &e) {
    //     cout<<e.what()<<endl;
    // }

    // string s="(x[0])+(x[1])";
    // const vector<double>v= {1.0254,1.25874};
    // cout<<put_value(s,v)<<endl;
    //
    // string s="x+y+z+3.023=2.0254+6.2547";
    // cout<<pre_string(s)<<endl;

    // string s= "x[0]+x[1]*x[2]/x[0]=30";
    // cout<<put_bracket(s,3)<<endl;

    // string s= "(x[0])+(x[1])*(x[0])-25.025";
    // vector<double>v= {1.089648254,2.8408496245};
    // cout<<fixed<<setprecision(12)<<partial_differentiate(s,v,0)<<endl;

    // vector<string> s= {
    //     "(x[0])+(x[1])*(x[0])",
    //     "2*(x[0])+(x[1])*(x[0])"
    // };
    // vector<double>v= {1.089648254,2.8408496245};
    // auto j= make_jacobi(s,v);
    // for (auto &x: j) {
    //     for (auto &y: x) {
    //         cout<<fixed<<setprecision(10)<<y<<"\t";
    //     }
    //     cout<<endl;
    // }

    // vector<string> s= {
    //     "(x[0])+(x[1])*3*(x[0])-25.345=0",
    //     "2*(x[0])+(x[1])*(x[0])-36.142=0"
    // };
    // s= make_function(s);
    //
    // for (auto &x: s) {
    //     cout<<x<<endl;
    // }

    vector<string> s = {
        "x[0]^2+x[1]^2+x[2]^2+x[3]^2+x[4]^2=55",
        "x[0]*x[1]+x[2]*x[3]=14",
        "x[1]^2-x[2]+x[3]*x[4]=21",
        "x[0]*x[4]-x[1]^2+x[3]=5",
        "x[2]^2+x[4]-x[0]*x[3]=10"
    };
    vector<double> v = {4, 5, 5.5, 4.5, 6.5};

    try {
        vector<double> soln= newton_raphson_solve(s,v);
        for (auto &x: soln) {
            cout<<fixed<<setprecision(8)<<x<<endl;
        }
    }
    catch (const exception &e) {
        cout<<e.what()<<endl;
    }
}