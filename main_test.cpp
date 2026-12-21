#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include "CallOption.h"
#include "PutOption.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"
#include "AsianCallOption.h"
#include "AsianPutOption.h"
#include "AmericanCallOption.h"
#include "AmericanPutOption.h"
#include "BlackScholesPricer.h"
#include "BlackScholesMCPricer.h"
#include "CRRPricer.h"
#include "BinaryTree.h"
 
using namespace std;
 
static int nbOk = 0, nbKo = 0;
static void check(const string& name, bool cond)
{
    cout << (cond ? "[OK] " : "[KO] ") << name << endl;
    (cond ? nbOk : nbKo)++;
}
static bool near(double a, double b, double tol) { return fabs(a - b) < tol; }
 
int main()
{
    cout << fixed << setprecision(6);
    const double S = 100, K = 100, T = 1.0, r = 0.05, sigma = 0.2;
 
    // ---------- PARTIE 1 : Black-Scholes ----------
    cout << "\n=== PARTIE 1 : Black-Scholes vanille ===\n";
    CallOption call(T, K);
    PutOption put(T, K);
    BlackScholesPricer bsCall(&call, S, r, sigma), bsPut(&put, S, r, sigma);
    cout << "Call = " << bsCall() << "  delta = " << bsCall.delta() << endl;
    cout << "Put  = " << bsPut()  << "  delta = " << bsPut.delta()  << endl;
    check("Call BS = 10.450584 (valeur de reference)", near(bsCall(), 10.450584, 1e-5));
    check("Put BS  = 5.573526 (valeur de reference)", near(bsPut(), 5.573526, 1e-5));
    check("Parite call-put : C - P = S - K e^{-rT}", near(bsCall() - bsPut(), S - K * exp(-r * T), 1e-9));
    check("delta call - delta put = 1", near(bsCall.delta() - bsPut.delta(), 1.0, 1e-9));
    check("payoff call(110)=10, call(90)=0", call.payoff(110) == 10 && call.payoff(90) == 0);
    check("payoff put(90)=10, put(110)=0", put.payoff(90) == 10 && put.payoff(110) == 0);
    check("GetOptionType", call.GetOptionType() == optionType::call && put.GetOptionType() == optionType::put);
    try { CallOption bad(-1, 100); check("expiry negatif -> exception", false); }
    catch (const invalid_argument&) { check("expiry negatif -> exception", true); }
    try { PutOption bad(1, -5); check("strike negatif -> exception", false); }
    catch (const invalid_argument&) { check("strike negatif -> exception", true); }
    try { BlackScholesPricer bad(static_cast<EuropeanVanillaOption*>(nullptr), S, r, sigma); check("option nulle -> exception", false); }
    catch (const invalid_argument&) { check("option nulle -> exception", true); }
    // delta par difference finie
    {
        double h = 1e-4;
        BlackScholesPricer up(&call, S + h, r, sigma), dn(&call, S - h, r, sigma);
        check("delta call = derivee numerique du prix", near(bsCall.delta(), (up() - dn()) / (2 * h), 1e-6));
    }
 
    // ---------- PARTIE 2 : CRR + digitales ----------
    cout << "\n=== PARTIE 2 : arbre CRR et digitales ===\n";
    BinaryTree<double> bt; bt.setDepth(3);
    for (int n = 0; n <= 3; n++) for (int i = 0; i <= n; i++) bt.setNode(n, i, 10 * n + i);
    cout << "BinaryTree N=3 :\n"; bt.display();
    check("BinaryTree getNode(3,2)=32", bt.getNode(3, 2) == 32);
 
    {
        // parametres CRR "a la main" (5 pas)
        double U = 0.05, D = -0.045, R = 0.01; int N = 5;
        CRRPricer crrC(&call, N, S, U, D, R);
        CRRPricer crrP(&put,  N, S, U, D, R);
        double pc = crrC(), pcf = crrC(true);
        cout << "CRR call N=5 : arbre = " << pc << "   formule fermee = " << pcf << endl;
        check("CRR : recurrence == formule fermee (call)", near(pc, pcf, 1e-10));
        check("CRR : recurrence == formule fermee (put)", near(crrP(), crrP(true), 1e-10));
        check("CRR : get(0,0) == operator()", near(crrC.get(0, 0), pc, 1e-12));
        try { CRRPricer bad(&call, 5, S, 0.05, -0.045, 0.10); check("arbitrage (R>U) -> exception", false); }
        catch (const invalid_argument&) { check("arbitrage (R>U) -> exception", true); }
        try { CRRPricer bad(nullptr, 5, S, U, D, R); check("option nulle -> exception", false); }
        catch (const invalid_argument&) { check("option nulle -> exception", true); }
        // CRR converge vers BS quand N grandit (parametrage de la section 8 ecrit a la main)
        cout << "Convergence CRR -> Black-Scholes (call, prix BS = " << bsCall() << ") :\n";
        double lastErr = 1e9;
        for (int n : {10, 50, 200, 1000})
        {
            double h = T / n;
            double u = exp((r + 0.5 * sigma * sigma) * h + sigma * sqrt(h)) - 1;
            double d = exp((r + 0.5 * sigma * sigma) * h - sigma * sqrt(h)) - 1;
            double rr = exp(r * h) - 1;
            CRRPricer p(&call, n, S, u, d, rr);
            double v = p(true);
            cout << "  N = " << setw(5) << n << "  CRR = " << v << "  erreur = " << fabs(v - bsCall()) << endl;
            lastErr = fabs(v - bsCall());
        }
        check("CRR N=1000 proche de BS (< 0.02)", lastErr < 0.02);
    }
 
    cout << "\n--- Digitales ---\n";
    EuropeanDigitalCallOption dCall(T, K);
    EuropeanDigitalPutOption dPut(T, K);
    BlackScholesPricer bsdC(&dCall, S, r, sigma), bsdP(&dPut, S, r, sigma);
    cout << "Digital call = " << bsdC() << "  delta = " << bsdC.delta() << endl;
    cout << "Digital put  = " << bsdP() << "  delta = " << bsdP.delta() << endl;
    check("digitale : call + put = e^{-rT}", near(bsdC() + bsdP(), exp(-r * T), 1e-12));
    check("digitale : delta call = - delta put", near(bsdC.delta(), -bsdP.delta(), 1e-12));
    check("payoff digitale call 1 si z>=K", dCall.payoff(100) == 1 && dCall.payoff(99.9) == 0);
    check("payoff digitale put 1 si z<=K", dPut.payoff(100) == 1 && dPut.payoff(100.1) == 0);
    {
        double h = 1e-4;
        BlackScholesPricer up(&dCall, S + h, r, sigma), dn(&dCall, S - h, r, sigma);
        check("delta digitale = derivee numerique", near(bsdC.delta(), (up() - dn()) / (2 * h), 1e-6));
    }
 
    // ---------- PARTIE 3 : Monte-Carlo, asiatiques ----------
    cout << "\n=== PARTIE 3 : Monte-Carlo et asiatiques ===\n";
    {
        BlackScholesMCPricer mc(&call, S, r, sigma);
        try { mc(); check("MC sans chemin -> exception", false); }
        catch (const runtime_error&) { check("MC sans chemin -> exception", true); }
        mc.generate(200000);
        auto ci = mc.confidenceInterval();
        cout << "MC call (200000 chemins) = " << mc() << "  IC95 = [" << ci[0] << " ; " << ci[1] << "]  BS = " << bsCall() << endl;
        check("MC call : le prix BS est dans l'IC95 (ou presque)", bsCall() > ci[0] - 0.05 && bsCall() < ci[1] + 0.05);
        check("getNbPaths = 200000", mc.getNbPaths() == 200000);
        mc.generate(100000);
        check("mise a jour incrementale : getNbPaths = 300000", mc.getNbPaths() == 300000);
        cout << "Apres 300000 chemins : " << mc() << endl;
        check("MC call a 300000 chemins proche de BS (< 0.1)", near(mc(), bsCall(), 0.1));
 
        BlackScholesMCPricer mcP(&put, S, r, sigma);
        mcP.generate(300000);
        cout << "MC put = " << mcP() << "  BS = " << bsPut() << endl;
        check("MC put proche de BS (< 0.1)", near(mcP(), bsPut(), 0.1));
 
        BlackScholesMCPricer mcD(&dCall, S, r, sigma);
        mcD.generate(300000);
        cout << "MC digital call = " << mcD() << "  BS = " << bsdC() << endl;
        check("MC digitale call proche de BS (< 0.01)", near(mcD(), bsdC(), 0.01));
 
        // IC se resserre quand N augmente
        BlackScholesMCPricer a(&call, S, r, sigma), b(&call, S, r, sigma);
        a.generate(1000); b.generate(100000);
        auto ca = a.confidenceInterval(), cb = b.confidenceInterval();
        cout << "Largeur IC (1000 chemins) = " << ca[1] - ca[0] << "   (100000 chemins) = " << cb[1] - cb[0] << endl;
        check("IC plus etroit avec plus de chemins", (cb[1] - cb[0]) < (ca[1] - ca[0]));
        try { BlackScholesMCPricer z(&call, S, r, sigma); z.generate(1); z.confidenceInterval(); check("IC avec 1 chemin -> exception", false); }
        catch (const runtime_error&) { check("IC avec 1 chemin -> exception", true); }
    }
 
    cout << "\n--- Options asiatiques ---\n";
    {
        vector<double> times = {0.25, 0.5, 0.75, 1.0};
        AsianCallOption aCall(times, K);
        AsianPutOption aPut(times, K);
        check("isAsianOption true / false pour une vanille", aCall.isAsianOption() && !call.isAsianOption());
        check("getExpiry = dernier pas de temps", aCall.getExpiry() == 1.0);
        check("getTimeSteps", aCall.getTimeSteps().size() == 4);
        vector<double> path = {90, 100, 110, 120};   // moyenne 105
        check("payoffPath asiatique call = (105-100)=5", near(aCall.payoffPath(path), 5.0, 1e-12));
        check("payoffPath asiatique put = 0", near(aPut.payoffPath(path), 0.0, 1e-12));
        check("payoffPath vanille = payoff(dernier prix)", near(call.payoffPath(path), 20.0, 1e-12));
 
        BlackScholesMCPricer mcA(&aCall, S, r, sigma);
        mcA.generate(300000);
        auto ci = mcA.confidenceInterval();
        cout << "Asiatique call MC = " << mcA() << " IC95 = [" << ci[0] << " ; " << ci[1] << "]\n";
        BlackScholesMCPricer mcV(&call, S, r, sigma);
        mcV.generate(300000);
        cout << "Vanille call MC   = " << mcV() << endl;
        check("asiatique call moins chere que la vanille (moyenne moins volatile)", mcA() < mcV());
        // pour m=1 l'asiatique == vanille
        AsianCallOption a1({1.0}, K);
        BlackScholesMCPricer mc1(&a1, S, r, sigma);
        mc1.generate(300000);
        check("asiatique a 1 date ~ call vanille (BS)", near(mc1(), bsCall(), 0.1));
 
        try { CRRPricer bad(&aCall, 5, S, 0.05, -0.045, 0.01); check("CRR refuse l'asiatique -> exception", false); }
        catch (const invalid_argument&) { check("CRR refuse l'asiatique -> exception", true); }
    }
 
    // ---------- PARTIE 4 (classes americaines seulement) ----------
    cout << "\n=== PARTIE 4 : classes d'options americaines ===\n";
    {
        AmericanCallOption aC(T, K);
        AmericanPutOption aP(T, K);
        check("isAmericanOption true pour americaine", aC.isAmericanOption() && aP.isAmericanOption());
        check("isAmericanOption false pour europeenne", !call.isAmericanOption());
        check("payoff americain call/put", aC.payoff(110) == 10 && aC.payoff(90) == 0 && aP.payoff(90) == 10 && aP.payoff(110) == 0);
        check("getExpiry americaine", aC.getExpiry() == T);
        try { AmericanPutOption bad(1, -1); check("americaine strike negatif -> exception", false); }
        catch (const invalid_argument&) { check("americaine strike negatif -> exception", true); }
    }
 
 
    // ---------- PARTIE 4 : CRR americain et approximation Black-Scholes ----------
    cout << "\n=== PARTIE 4 : CRRPricer americain et constructeur Black-Scholes ===\n";
    {
        // Constructeur (option, N, S0, r, sigma) : U, D, R de la section 8
        CRRPricer bsTreeC(&call, 1000, S, r, sigma);
        CRRPricer bsTreeP(&put, 1000, S, r, sigma);
        double cC = bsTreeC(), cP = bsTreeP();
        cout << "CRR(BS) N=1000 : call = " << cC << " (BS " << bsCall() << ")   put = " << cP << " (BS " << bsPut() << ")" << endl;
        check("constructeur BS : call europeen CRR proche de BS (< 0.02)", near(cC, bsCall(), 0.02));
        check("constructeur BS : put europeen CRR proche de BS (< 0.02)", near(cP, bsPut(), 0.02));
        check("constructeur BS : formule fermee == arbre", near(bsTreeC(true), cC, 1e-8));
 
        // Comparaison CRR / Monte-Carlo / formule fermee Black-Scholes (section 8)
        BlackScholesMCPricer mcC(&call, S, r, sigma);
        mcC.generate(300000);
        cout << "Call europeen : BS = " << bsCall() << "  CRR = " << cC << "  MC = " << mcC() << endl;
        check("call europeen : CRR et Monte-Carlo concordent (< 0.15)", near(cC, mcC(), 0.15));
 
        try { CRRPricer bad(&call, 0, S, r, sigma); check("constructeur BS : depth 0 -> exception", false); }
        catch (const invalid_argument&) { check("constructeur BS : depth 0 -> exception", true); }
        try { CRRPricer bad(nullptr, 10, S, r, sigma); check("constructeur BS : option nulle -> exception", false); }
        catch (const invalid_argument&) { check("constructeur BS : option nulle -> exception", true); }
        try { CRRPricer bad(&call, 1, S, r, 5.0); check("constructeur BS : arbitrage (sigma enorme, N=1) -> exception", false); }
        catch (const invalid_argument&) { check("constructeur BS : arbitrage (sigma enorme, N=1) -> exception", true); }
 
        // Options americaines
        AmericanCallOption amC(T, K);
        AmericanPutOption amP(T, K);
        CRRPricer treeAC(&amC, 1000, S, r, sigma);
        CRRPricer treeAP(&amP, 1000, S, r, sigma);
        double pAC = treeAC(), pAP = treeAP();
        cout << "Americain N=1000 : call = " << pAC << " (europeen " << cC << ")   put = " << pAP << " (europeen " << cP << ")" << endl;
        check("call americain == call europeen (pas de dividende)", near(pAC, cC, 1e-8));
        check("put americain > put europeen (prime d'exercice anticipe)", pAP > cP + 0.1);
        check("put americain >= valeur intrinseque a la racine", pAP >= put.payoff(S));
        try { treeAP(true); check("formule fermee americaine -> exception", false); }
        catch (const logic_error&) { check("formule fermee americaine -> exception", true); }
 
        // Politique d'exercice sur un petit arbre
        double U = 0.05, D = -0.045, R = 0.01; int N = 20;
        AmericanPutOption aPs(T, K);
        AmericanCallOption aCs(T, K);
        CRRPricer tp(&aPs, N, S, U, D, R), tc(&aCs, N, S, U, D, R);
        tp.compute(); tc.compute();
        bool putOk = true, putHist = true, callOk = true, valueOk = true;
        for (int n = 0; n <= N; n++)
            for (int i = 0; i <= n; i++)
            {
                double s = S * pow(1 + U, i) * pow(1 + D, n - i);
                if (tp.get(n, i) < aPs.payoff(s) - 1e-12) valueOk = false;           // H >= intrinseque
                if (tc.get(n, i) < aCs.payoff(s) - 1e-12) valueOk = false;
                if (n < N && aCs.payoff(s) > 0 && tc.getExercise(n, i)) callOk = false; // call : jamais d'exercice anticipe dans la monnaie
                if (n < N && tp.getExercise(n, i) && tp.get(n, i) != aPs.payoff(s)) putHist = false; // si exercice, H = intrinseque
            }
        // noeud tres dans la monnaie pour le put : exercice immediat
        putOk = tp.getExercise(N - 1, 0) && tp.getExercise(N, 0);
        check("H(n,i) >= valeur intrinseque partout (americain)", valueOk);
        check("call americain : jamais exerce avant l'echeance quand il est dans la monnaie", callOk);
        check("put americain : si exercice alors H = valeur intrinseque", putHist);
        check("put americain : exercice immediat sur les noeuds tres dans la monnaie", putOk);
        check("put americain : prix a la racine >= valeur intrinseque", tp.get(0, 0) >= aPs.payoff(S));
        check("put europeen : getExercise toujours faux", !CRRPricer(&put, N, S, U, D, R).getExercise(3, 1) && !CRRPricer(&put, N, S, U, D, R).getExercise(0, 0));
        check("arbre americain : get(n,i) coherent avec operator()", near(tp.get(0, 0), tp(), 1e-12));
 
        cout << "Prix du put americain selon N (S=K=100, T=1, r=5%, sigma=20%) :\n";
        for (int n : {10, 50, 200, 1000})
        {
            CRRPricer t(&amP, n, S, r, sigma);
            cout << "  N = " << setw(5) << n << "  put americain = " << t() << endl;
        }
    }
 
    cout << "\n==== BILAN : " << nbOk << " OK, " << nbKo << " KO ====\n";
    return nbKo == 0 ? 0 : 1;
}
 