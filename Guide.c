FÖRESTÄLLT FLÖDESSCHEMA
// STEG 1.0: Inläsning från fil...
//1.0.1 Läser in en beskrivning av en [riktad graf] (textfil)
//1.0.2 Programmet ska ta namnet på en fil med grafbeskrivningen som kommandoradsparameter.
// 1.0.3 • Filen kan innehålla blankrader och kommentarsrader som ska ignoreras.
//			- En kommentarsrad inleds med tecknet #.
      • Första raden (förutom blank- och kommentarsrader) innehåller ett heltal med antalet kanter i grafen.
      • Övriga rader innehåller en båge var:
//			- Raderna innehåller två nodnamn var separerade av mellanslag.
//			- Raderna kan inledas med blanktecken som ska ignoreras.
//			- Raderna kan avslutas med mellanslag och extra text som också ska ignoreras.
			- Nodnamnen består av alfanumeriska tecken och är vardera max 40 tecken långa.
//				○ Alfanumeriska tecken inkluderar tecknen 0-9, a-z, A-Z.
//			- Avslutande rad i filen kan sakna radslut.
//	  • Textfilen kan vara i unix eller dos-format.
//	  • Det finns inga dubblettbågar i filen.
      Exempel:
	  # Some airline network
	  8
	  UME BMA # Umea-Bromma
	  BMA UME # Bromma-Umea
	  BMA MMX # Bromma-Malmo
	  MMX BMA # Malmo-Bromma
	  BMA GOT # Bromma-Goteborg
	  GOT BMA # Goteborg-Bromma

	  LLA PJA # Lulea-Pajala
	  PJA LLA # Pajala-Lulea

// Steg 1.1 ... och uppbyggnad av grafen // is_connected.c har main med #include <graph.h>
// 1.1.1 Implementera nödvändigt i graph.c.
// 		Helt klart onödigt: graph_: delete_node | delete_edge | _print
// 1.1.2 Impelemntera helt klart: bool nodes_are_equal(const node *n1,const node *n2); (finns i graph.h)
//		Sedan returnera true om noderna anses vara identiska.
// 1.1.3 Lagra en flagga i varje nod som indikerar om en nod är besökt eller inte

// Steg 1 Körs slutligen med "> ./isConnected airmap1.map"

STEG 2: Inläsning fråga från användaren
2.1 Exempelutskrifter:
Enter origin and destination (quit to exit): UME GOT
There is a path from UME to GOT.
Enter origin and destination (quit to exit): UME PJA
There is no path from UME to PJA.

Enter origin and destination (quit to exit): UME UME
There is a path from UME to UME.

Enter origin and destination (quit to exit): quit
Normal exit.

2.2 Krav:
	Efter start så ska startnod (origin) och slutnod (destination) efterfrågas.
		- Om användaren skriver in två nodnamn så ska programmet besvara frågan om det finns en väg från startnod till slutnod.
		- Om namnen är identiska anses det alltid finnas en väg mellan noderna.
		- Om användaren i stället skriver quit så ska programmet avslutas.
		- Om felaktiga indata ges ska lämpliga felmeddelanden skrivas ut och frågan upprepas.
2.3 Felkontroll:
	Om kart-filen inte följer specifikationen så ska ett felmeddelande skrivas ut och programmet avslutas. Det är speciellt viktigt att ett fel i kartfilen inte får programmet att krascha eller fastna i en oändlig loop. Däremot behöver t.ex. allokerat minne inte återlämnas.

	//Avslut via exit(EXIT_FAILURE) eller return EXIT_FAILURE från main() är båda okej.
	Om användaren skriver in noder som inte finns eller använder felaktig syntax så ska ett lämpligt felmeddelande skrivas ut och frågan ställas på nytt.

/* STEG 3: Bredden först sökning - Pseudokod:
3.1 Algoritm breadthFirst(Node n, Graph g)
	input: A node n in a graph g to be traversed
Queue q ← empty();
visited(n, g) // Marks the node as visited
q ← enqueue(n, q);
while not isempty(q) do
	newNode ← front(q)
	q ← dequeue(q);
	neighbourSet ← neighbours(newNode, g);
	for each neighbour in neighbourSet do
		if not isVisited(neighbour)
			visited(neighbour, g);
			q ← enqueue(neighbour, q);
*/

(STEG 4:)
Frågor att tänka på:
	• Hur ska nodnamnen, noder, grafen, representeras? Vilken datatyp har ansvar för att avallokera dynamiskt minne? Var tydlig i din design om var det ansvaret hamnat.
	//• Hur ska du hålla reda på om en nod är sedd (seen) av bredden-först-algoritmen? Lagra en flagga i varje nod eller separat?
	• Hur ska grafen nollställas mellan varje fråga?
	• Hanterar din kod frågan startnod==slutnod?
	//• Hur modifierar du bredden-först-algoritmen från föreläsningsanteckningarna till att hitta till slutnoden?

Tips
	• //Vid inläsningen av grafen är det lämpligt att läsa in varje rad till en buffert med fgets.
	• Det finns mycket hjälp att få från utdelad kod från föreläsningarna, t.ex. funktioner för att avgöra om en rad är blank eller en kommentarsrad.
	• //För att tolka nodnamn så är funktionen sscanf användbar (och formatsträngen "%s %s" likaså).
		○ Tänk på att sscanf returnerar antalet lyckade matchningar, något som kan underlätta felhanteringen.
		○ //scanf -funktionerna tar också formatsträngen "%40s" för att begränsa längden på det indata som läses in.
	• För inläsning av svar från användaren är kombinationen fgets från stdin till en buffert och sscanf på nämnda buffert förmodligen den bästa lösningen.
	• Bryt ner problemet i delproblem och implementera dellösningarna i egna funktioner.
	• Implementera debug-funktioner som skriver ut innehållet i dina datatyper1 för att kontrollera att din implementation uppför sig som du förväntar dig!
	• Testa för minnesläckor och -fel på delproblem, t.ex. genom att läsa in en liten graf och sedan avallokera den. På så sätt kan du upptäcka problem tidigt.
