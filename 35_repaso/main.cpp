//1. Representación básica y recorrido (BFS, DFS) — fácil
// Objetivo: implementar representación con lista de adyacencia y recorrer con BFS y DFS.
// Entrada: n m (n nodos, m aristas), luego m líneas u v (arista no dirigida).
// Salida: orden de visita BFS desde nodo 1 y orden de visita DFS desde nodo 1.
// Restricciones: 1 ≤ n ≤ 10^5, 0 ≤ m ≤ 2·10^5.
// Pista: usar vector<vector<int>>; marcar visitados; ordenar adyacencias si quieres determinismo.
// Complejidad: O(n + m).
#include <iostream>
#include <vector>
#include <bits/stdc++.h>
#include <queue>
#include <stack>
#include <list>
using namespace std;


//DFS (Depth-First Search)
//BFS (Breadth-First Search)
// Lista adyacencia
class grafo{
    private:
        int n;  // número de nodos
        vector<vector<int>> adj;  // lista de adyacencia
    public:
        grafo(int n) : n(n), adj(n + 1) {}
        void agregarArista(int u, int v) {
            if (u < 1 || v < 1 || u > n || v > n) {
                cerr << "⚠️ Error: arista fuera de rango (" << u << ", " << v << ")\n";
                return;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        // Método para contar las aristas del grafo
        int contarAristas() const {
            int suma_grados = 0;
            for (int i = 1; i <= n; ++i) {
                suma_grados += adj[i].size();
            }
            return suma_grados / 2; // Cada arista se cuenta dos veces en un grafo no dirigido
        }

        void ordenarAdyacencias() {
            for (auto& vecinos : adj) {
                sort(vecinos.begin(), vecinos.end());
            }        
        }
        void dfs(int inicio, vector<bool>& visitado) {
            visitado[inicio] = true; // marcar como visitado
            cout << inicio << " "; // procesar nodo (aquí imprimir)
            for (int vecino : adj[inicio]) { // recorrer vecinos
                if (!visitado[vecino]){ // si no visitado
                    dfs(vecino, visitado); // llamada recursiva
                }
            }
        }
        void bfs(int inicio) {
            vector<bool> visitado(n + 1, false); // marcar visitados
            queue<int> q; // cola para BFS
            visitado[inicio] = true; // marcar inicio
            q.push(inicio); // encolar inicio
            while (!q.empty()) { // mientras cola no vacía ejecuta bucle
                int nodo = q.front(); // obtener nodo al frente
                q.pop(); // desencolar
                cout << nodo << " "; // procesar nodo (aquí imprimir)
                for (int vecino : adj[nodo]) { // recorrer vecinos
                    if (!visitado[vecino]) { // si no visitado
                        visitado[vecino] = true; // marcar como visitado
                        q.push(vecino); // encolar vecino
                    }
                }
            }
        };
        void bfs2(int inicio){
            vector<bool>visitado(n + 1, false);
            queue<int>q;
            visitado[inicio] = true;
            q.push(inicio);
            while (!q.empty()){
              int nodo = q.front();
              q.pop();
              cout << nodo << " ";
              for(int vecino: adj[nodo]){
                if(!visitado[vecino]){
                    visitado[vecino] = true;
                    q.push(vecino);
                };
              };  
            };
            
        };
        int obtenerNodos() const {
            return n;
        };

        // Getter para obtener los vecinos de un nodo (devuelve una referencia constante)
        const vector<int>& obtenerVecinos(int nodo) const {
            return adj[nodo];
        };

};


// 2. Distancias en un grafo no dirigido (BFS nivel) — fácil
// Objetivo: calcular distancia mínima en número de aristas desde una fuente s a todos los nodos.
// Entrada: n m, m aristas, s.
// Salida: n números con distancia o -1 si inalcanzable.
// Pista: BFS con cola y array de distancias inicializado en -1.
// Complejidad: O(n + m).

class grafodos{
    private:
        int n;
        vector<vector<int>> adj;
    public:
        grafodos(int nodos) : n(nodos), adj(nodos + 1) {}
        void agregarArista(int u, int v) {
            if (u < 1 || v < 1 || u > n || v > n) {
                cerr << "⚠️ Error: arista fuera de rango (" << u << ", " << v << ")\n";
                return;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<int> bfsDistancias(int inicio) { // devuelve vector de distancias desde inicio
            vector<int> distancia(n + 1, -1); // inicializar distancias en -1
            queue<int> q; // inicia queue para BFS
            distancia[inicio] = 0; // distancia al inicio es 0
            q.push(inicio); // encolar inicio
            while (!q.empty()) { // mientras cola no vacía
                int nodo = q.front(); // obtener nodo al frente
                q.pop(); // desencolar
                for (int vecino : adj[nodo]) { // recorrer vecinos
                    if (distancia[vecino] == -1) { // no visitado
                        distancia[vecino] = distancia[nodo] + 1; // actualizar distancia
                        q.push(vecino); // encolar vecino
                    }
                }
            }
            return distancia;
        }
};

// 3. Detección de ciclo en grafo dirigido — fácil/medio
// Objetivo: determinar si existe un ciclo en grafo dirigido.
// Entrada: n m, m aristas dirigidas.
// Salida: "SI" o "NO".
// Pista: usar DFS con marcas: 0=no visitado,1=en pila,2=procesado. Si ves un 1 => ciclo.
// Complejidad: O(n + m).

class grafotres{
    private:
        int n;
        vector<vector<int>> adj;
    public:
    grafotres(int nodos) : n(nodos), adj(nodos + 1) {};

    void agregarArista(int u, int v) {
        if (u < 1 || v < 1 || u > n || v > n) {
            cerr << "⚠️ Error: arista fuera de rango (" << u << ", " << v << ")\n";
            return;
        };
        adj[u].push_back(v);
    }
    bool dfsDetectarCiclo(int nodo, vector<int>& estado) { // 0=no visitado,1=en pila,2=procesado
        estado[nodo] = 1; // marcar como en pila
        for (int vecino : adj[nodo]) {
            if (estado[vecino] == 1) {
                return true; // ciclo detectado
            };
            if (estado[vecino] == 0) {
                if (dfsDetectarCiclo(vecino, estado)) {
                    return true; // ciclo detectado en llamada recursiva
                };
            };
        };
        estado[nodo] = 2; // marcar como procesado
        return false; // no se detectó ciclo
    };
};
// 4. Ordenamiento topológico (Kahn o DFS) — medio
// Objetivo: producir un orden topológico o indicar que no existe.
// Entrada: n m, m aristas dirigidas (u → v).
// Salida: orden topológico de los n nodos o "IMPOSSIBLE" si hay ciclo.
// Pista: Kahn con queue y grado de entrada; versión DFS con postorden.
// Complejidad: O(n + m).

// 5. Caminos más cortos en un grafo dirigido con pesos no negativos — medio
// Entrada: n m, m líneas u v w, s.
// Salida: distancias (o INF si no llega).
// Pista: priority_queue (min-heap) con pares (dist, nodo).
// Complejidad: O((n + m) log n).

// Ejemplos de enunciado corto con formato (ejercicio 5: Dijkstra)

// Entrada ejemplo:
// 5 6
// 1 2 3
// 1 3 1
// 3 2 1
// 2 4 2
// 3 5 10
// 4 5 3
// 1
// Salida ejemplo:
// 0 2 1 4 7
class dijkstra{
    private:
        int n;
        vector<vector<pair<int, int>>> adj; // par<vecino, peso>
    public:
        dijkstra(int nodos) : n(nodos), adj(nodos + 1) {};
        void agregarArista(int u, int v, int w) {
            if (u < 1 || v < 1 || u > n || v > n) {
                cerr << "⚠️ Error: arista fuera de rango (" << u << ", " << v << ")\n";
                return;
            };
            adj[u].push_back({v, w});
        }
        vector<int> dijkstraDistancias(int inicio) {
            vector<int> distancia(n + 1, INT_MAX);
            distancia[inicio] = 0;
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
            pq.push({0, inicio});
            while (!pq.empty()) {
                auto [distActual, nodo] = pq.top();
                pq.pop();
                if (distActual > distancia[nodo]) continue; // ya tenemos mejor distancia
                for (auto [vecino, peso] : adj[nodo]) {
                    if (distancia[nodo] + peso < distancia[vecino]) {
                        distancia[vecino] = distancia[nodo] + peso;
                        pq.push({distancia[vecino], vecino});
                    };
                };
            };
            return distancia;
        };
};
// 6. Camino más corto con pesos negativos (Bellman-Ford) — medio
// Objetivo: detectar si hay ciclo negativo accesible y calcular distancias.
// Entrada: n m, aristas u v w, s.
// Salida: distancias o "CICLO_NEGATIVO" si existe.
// Pista: relajar m aristas n-1 veces; una iteración extra detecta ciclos.
// Complejidad: O(n·m).

// 7. Componente fuertemente conexa (Kosaraju o Tarjan) — medio
// Objetivo: listar SCCs de un grafo dirigido.
// Entrada: n m, aristas dirigidas.
// Salida: número de SCCs y componentes (cada componente lista de nodos).
// Pista: Kosaraju: primer DFS orden postorden, invertir grafo, segundo DFS. Tarjan usa stack y low-link.
// Complejidad: O(n + m).

// 8. MST — Prim y Kruskal — medio
// Objetivo: calcular peso total del árbol de expansión mínima de un grafo conexo no dirigido con pesos.
// Entrada: n m, aristas u v w.
// Salida: peso del MST (o "NO_CONEXO").
// Pista: Kruskal con Union-Find (DSU) ordenando aristas; Prim con heap desde cualquier nodo.
// Complejidad: Kruskal O(m log m), Prim O((n + m) log n).

// 9. K caminos más cortos (variantes de Dijkstra / path reconstruction) — medio/difícil
// Objetivo: encontrar no solo distancias sino reconstruir camino mínimo desde s a t.
// Entrada: grafo con pesos no negativos, s, t.
// Salida: distancia y secuencia de nodos del camino.
// Pista: mantener padre[] durante Dijkstra; reconstruir retrocediendo desde t.
// Complejidad: O((n + m) log n).

// 10. Flujo máximo (Edmonds-Karp / Dinic) — difícil
// Objetivo: calcular flujo máximo entre fuente y sumidero en grafo dirigido con capacidades.
// Entrada: n m, luego m aristas u v cap, s, t.
// Salida: valor del flujo máximo.
// Pista: Edmonds-Karp (BFS en red residual) O(V·E^2) simple; Dinic es preferible O(E sqrt(V)) o mejor.
// Complejidad: varía; Dinic O(min(V^{2/3}, E^{1/2})·E).

// 11 - Árbol de expansión mínima con restricciones (Kruskal + filtros) — difícil
// Objetivo: construir MST pero con obligación de incluir/excluir ciertas aristas (por ejemplo must-use/must-not-use).
// Entrada: aristas con flags include/exclude.
// Salida: peso MST válido o "NO_POSIBLE".
// Pista: procesar primero aristas obligatorias uniendo en DSU, verificar ciclos; luego Kruskal sobre resto ignorando excluidas.
// Complejidad: O(m log m).

// 12. Caminos más cortos en grafos grandes y consultas (multi-source / multi-target) — difícil
// Objetivo: resolver múltiples consultas de distancia en grafo con muchas consultas; optimizar tiempo.
// Idea: si las fuentes son pocas, correr Dijkstra por fuente; si grafo no dirigido y muchas consultas, usar preprocessing (ej. centroid decomposition o landmarks).
// Pista: evaluar trade-off: preprocesamiento vs por-consulta.
// Complejidad: depende de la técnica.

int main() {
    //ios::sync_with_stdio(false); // Desactivar la sincronización con C stdio
    //select class
    cout << "Ingrese la clase (1-12): ";
    int clase;
    cin >> clase;
    switch (clase) {
    case 1:{
        // Código para la clase 1
        cin.tie(nullptr); // Desvincular cin de cout para mejorar la velocidad de entrada/salida
        cout << "Ingresar Nodos y Aristas:" << endl;
        int n, m; // número de nodos y aristas
        cin >> n >> m; // leer n y m
    
        grafo g(n); // crear grafo con n nodos
        cout << "Ingresar Aristas (u v):" << endl;
        for (int i = 0; i < m; i++) { // leer m aristas
            int u, v; // nodos de la arista
            cin >> u >> v; // leer arista u v
            g.agregarArista(u, v); // agregar arista al grafo
        }
    
        g.ordenarAdyacencias(); // ordenar adyacencias para determinismo en recorridos
    
        cout << "BFS desde 1: ";
        g.bfs(1);
        cout << "\nDFS desde 1: ";
        vector<bool> visitado(n + 1, false);
        g.dfs(1, visitado);
        cout << "\n";
        break;
    }

    case 2: {
        // Código para la clase 2
        int n = 5, m = 4, s = 1;
        grafodos g(n);
        g.agregarArista(1, 2);
        g.agregarArista(2, 3);
        g.agregarArista(1, 4);
        g.agregarArista(4, 5);

        auto dist = g.bfsDistancias(s);
        for (int i = 1; i <= n; i++)
            cout << dist[i] << " ";
        break;
    }
    case 3: {
        int *n = new int;
        *n = 4;
        cout << n << endl;
        //for(int i = 0; i < *n; i++) {
        //    cout << i << endl;
        //};
        //crear vector
        vector<int>vec;
        for(int i=0;i< *n; i++){
           vec.push_back(i);
        };
        for(int vectores: vec){
            cout << vectores <<endl;
        };
        cout << "Tamaño de vector: " << vec.size() << endl;
        vec.reserve(20);
        cout << "Espacio: " << vec.capacity() << endl;
        cout << "Está vacío?: " << (vec.empty() ? "True" : "False")<< endl;

        break;
    }
    case 4: {
        int *n= new int;
        *n = 20;
        list<int> listita;
        for(int i=0;i < *n; i++){
            listita.push_back(i);
        };
        for(int x: listita){
            cout << x << endl;
        };
        cout << "Tamaño de lista: " << listita.size() << endl;
        cout << "Está vacío?: " << (listita.empty() ? "True" : "False")<< endl;
        cout << "Primero: " << listita.front() << endl;
        cout << "Último: " << listita.back() << endl;

        for(int& x: listita){
            x = 20;
            cout << x << endl;
        };
        break;
    }
    case 5: {
        // vector<int> vec;
        // int *n = new int;
        // *n = 3;
        // for(int i =0; i < *n; i++){
        //     vec.push_back(i);
        // };
        // cout << "valores: ";
        // for(int x: vec){
        //     cout  << x << ",";
        // };

        // vec.insert(vec.begin() + 2, 10);
        // cout << "Edición: ";
        // for(int x: vec){
        //     cout << x << ",";
        // };

        // //Eliminar
        // vec.erase(vec.begin()+2);

        // cout << "Eliminar: ";
        // for(int x: vec){
        //     cout << x << ",";
        // };
        // std::list<int>milista;
        // milista.push_back(2);
        // milista.push_back(3);
        // milista.push_back(4);
        // milista.push_back(5);
        // milista.push_back(6);
        // milista.push_back(7);
        // cout << "Lista: "<< endl;
        // for(int x: milista){
        //     cout << x << ",";
        // };
        // auto borrar = std::next(milista.begin(),3);
        // milista.erase(borrar);
        
        // cout << "Eliminar lista: "<< endl;
        // for(int x: milista){
        //     cout << x << ",";
        // };
        // cout <<endl << "Tamaño: " << milista.size()<<endl;

        // milista.clear();
        // cout << milista.size()<< endl;
        vector<int> vec2(5, 2);
        for(int x: vec2){
            cout<< x << " ";
        };
        break;
    }
    case 6: {
        queue<int>q;
        q.push(1);
        q.push(2);
        q.push(3);
        q.push(4);
        q.push(5);

        while(!q.empty()){
            cout<< q.front() << " ";
            q.pop();
        };
        break;
    }
    case 7: {
        cin.tie(nullptr); // Desvincular cin de cout para mejorar la velocidad de entrada/salida
        cout << "Ingresar Nodos y Aristas:" << endl;
        int n, m; // número de nodos y aristas
        cin >> n >> m; // leer n y m
    
        grafo g(n); // crear grafo con n nodos
        cout << "Ingresar Aristas (u v):" << endl;
        for (int i = 0; i < m; i++) { // leer m aristas
            int u, v; // nodos de la arista
            cin >> u >> v; // leer arista u v
            g.agregarArista(u, v); // agregar arista al grafo
        }
        int inicio;
        cin >> inicio;
        g.bfs2(inicio);
        break;
    }
    default:
        break;
    }

    return 0;
}