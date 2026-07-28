# B-Trees in C++ (LEDA)

Υλοποίηση **B-Trees** σε C++ με χρήση της βιβλιοθήκης [LEDA](https://www.algorithmic-solutions.info/leda_manual/MANUAL.html), με βάση τους ψευδοκώδικες του βιβλίου *Introduction to Algorithms* (CLRS, 3rd edition, 2009). Το project περιλαμβάνει επίσης πειραματική σύγκριση απόδοσης της δικής μας υλοποίησης B-Tree με δύο έτοιμες δομές δεδομένων της LEDA: `dictionary` και `sortseq`.

## Περιεχόμενα

- [`b_trees.cpp`](./b_trees.cpp) — δική μας υλοποίηση B-Tree
- [`dict.cpp`](./dict.cpp) — δοκιμές με το `dictionary` της LEDA
- [`sortseq.cpp`](./sortseq.cpp) — δοκιμές με το `sortseq` της LEDA

## Περιγραφή

### B-Trees (`b_trees.cpp`)

Η υλοποίηση αποτελείται από δύο κλάσεις:

- μία γενική κλάση για το **B-Tree** (δημιουργία άδειου δέντρου με ορισμό της τάξης του)
- μία κλάση για τα **B-Tree nodes**, υπεύθυνη για τη διαχείριση των μεταβολών στους κόμβους του δέντρου

Οι βασικές λειτουργίες (`insert`, `search`, `split node`, `fill`, `merge`, `delete`) ακολουθούν όσο το δυνατόν πιστότερα τους ψευδοκώδικες του CLRS.

Η συνάρτηση `performancetest()` δημιουργεί έναν αριθμό τυχαίων τιμών, τις εισάγει στο δέντρο και μετρά τον χρόνο εκτέλεσης για `insert`, `search` και `delete`.

### Dictionary (`dict.cpp`)

Δοκιμές πάνω στη δομή `dictionary` της LEDA με τυχαίες τιμές (χωρίς ορισμό τάξης, καθώς πρόκειται για δυαδικό δέντρο και όχι B-Tree). Για την αναζήτηση χρησιμοποιείται η συνάρτηση `lookup`.

### Sortseq (`sortseq.cpp`)

Αντίστοιχες δοκιμές πάνω στη δομή `sortseq` της LEDA, με την ίδια λογική όπως στο dictionary (τυχαίες τιμές, χρήση `lookup` για αναζήτηση).

## Αποτελέσματα

Οι δοκιμές έγιναν με **1 εκατομμύριο τυχαίες τιμές** (B-Tree τάξης 10) και μετρήθηκαν οι χρόνοι για insert, search και delete σε κάθε δομή.

**Παρατηρήσεις:**
- Στο **B-Tree**, η αναζήτηση και η εισαγωγή είναι αρκετά γρήγορες, αλλά η διαγραφή είναι σημαντικά πιο αργή σε σχέση με τις άλλες λειτουργίες.
- Στο **dictionary**, όλες οι λειτουργίες είναι πολύ γρήγορες, με τη μεγαλύτερη (θεωρητική) καθυστέρηση να εμφανίζεται στο insert.
- Στο **sortseq**, το insert είναι η πιο αργή λειτουργία, αλλά συνολικά η δομή παραμένει γρήγορη.

Συνολικά, μεταξύ των τριών, το **dictionary** ήταν η ταχύτερη δομή σε όλους τους τομείς, ακολουθούμενο από το **sortseq** και τέλος το **B-Tree**.

## Απαιτήσεις

- Compiler C++ (g++)
- Εγκατεστημένη η βιβλιοθήκη [LEDA](https://www.algorithmic-solutions.info/leda_manual/MANUAL.html) στο `/usr/local/LEDA`

## Μεταγλώττιση & Εκτέλεση

**B-Trees**
```bash
g++ -I/usr/local/LEDA/incl -L/usr/local/LEDA -o b_trees b_trees.cpp -lleda -lX11
./b_trees
```

**Dictionary**
```bash
g++ -I/usr/local/LEDA/incl -L/usr/local/LEDA -o dict dict.cpp -lleda -lX11
./dict
```

**Sortseq**
```bash
g++ -I/usr/local/LEDA/incl -L/usr/local/LEDA -o sortseq sortseq.cpp -lleda -lX11
./sortseq
```

## Βιβλιογραφία

- [CLRS2009] T. Cormen, C. Leiserson, R. Rivest, and C. Stein. *Introduction to Algorithms*, MIT Press, 3rd edition, 2009.
- [LEDA Manual](https://www.algorithmic-solutions.info/leda_manual/MANUAL.html)
- [GeeksforGeeks – Introduction of B-Tree](https://www.geeksforgeeks.org/introduction-of-b-tree-2/)

## Συγγραφέας

Χρήστος Ψαθογιαννάκης — Τμήμα Μηχανικών Η/Υ & Πληροφορικής, Πανεπιστήμιο Πατρών
