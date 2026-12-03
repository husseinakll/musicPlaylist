#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <cctype>

	using namespace std;

	struct similar_Track {
		int S_ID;
		string title;
		string artist;
		similar_Track* next;
	};

	struct Track {
		int T_ID;
		string title;
		string artist;
		int duration;
		time_t addedAt;
		Track* prev, * next;
		similar_Track* sT_head;
	};

	struct playlist {
		Track* head, * tail;
	};

	struct libraryNode {
		Track* track;
		bool liked;
		int playCount;
		time_t lastPlayed;
		libraryNode* prev, * next;
	};

	struct libraryList {
		libraryNode* head, * tail;
	};

	struct deletedDoublyNodes {
		Track* track;
		libraryNode* libNode;
		int prevID;
		int libPrevID;
		deletedDoublyNodes* next,* prev;

	};
	struct delList {
		deletedDoublyNodes* head, * tail;
	};

	struct history {
		int tid;
		history* next;
	};
	
	

	struct queueNode {
		Track* track;
		queueNode* next;
	};
	struct trackQueue {
		queueNode* front, * rear;
	};

	string trim(string s);
	string getField(string s, int n);
	Track* findTrack(playlist& pl, int id);
	void appendTrack(playlist& pl, Track* t);
	time_t parseDate(string str);
	void appendSimilar(Track* current, similar_Track* s);
	void appendLibrary(libraryList& lib, libraryNode* t);
	void printPlaylist(playlist& pl);
	void printLibrary(libraryList& lib);
	bool parse_file(const string& name, playlist& pl, libraryList& lib);
	void addTrack(playlist& pl, int id, string title, string artist, int duration, time_t addedAt, similar_Track* simHead, int afterID);
	void printBackward(playlist& pl);
	void removeLibraryEntry(libraryList& lib, Track* t);

	void removeTracksBefore(playlist& pl, libraryList& lib, time_t cutoff);
	void freeTrack(Track* t);
	void unlinkTrack(playlist& pl, Track* t);

	Track* largestSim(playlist* pl);
	libraryNode* findNode(libraryList& lib, Track* t);
	void addToLibrary(playlist& pl, libraryList& lib, int id);
	bool deleteTrack(delList& del, playlist& pl, libraryList& lib, int ID);
	//void pushDeleted(libraryNode* l, Track* t, int tprev, int lprev);
	void unlinkNode(libraryList& lib, libraryNode* l);
	bool removeFromLibrary(libraryList& lib, int id);
	bool moveTrack(playlist& pl, int id, string direction);
	void swapTracks(playlist& pl, Track* p, Track* t);
	void freeAll(playlist& pl, libraryList& lib);
	libraryNode** topKPlayed(libraryList& lib, int k, int& count);
	void insertionSortLib(libraryList& lib);
	libraryNode* splitList(libraryNode* head);
	libraryNode* mergeLists(libraryNode* a, libraryNode* b);
	libraryNode* mergeSortRec(libraryNode* head);
	void mergeSortLib(libraryList& lib);
	void enqueue(trackQueue& q, Track* t);
	Track* dequeue(trackQueue& q);
	string toLower(string s);
	trackQueue searchArtist(playlist& pl, string sub);
	int removeUnpopular(libraryList& lib, int threshold);
	bool undoDelete2(delList& del, history*& redoTop, playlist& pl, libraryList& lib, int times);
	string dateToString(time_t t);
	bool saveToFile(const string& name, playlist& pl, libraryList& lib);
	void generateFile(const string& name, int n);
	void compareSorts();
	int readInt(string msg);
	string readLine(string msg);
	void pushRedo(history*& top, int id);
	int popRedo(history*& top);
	void clearRedo(history*& top);
	void redoDel(delList& del, history*& redoTop, playlist& pl, libraryList& lib, int times);
	void freeDeleted(delList& del);
	int main()
	{
		playlist pl = { nullptr, nullptr };
		libraryList lib = { nullptr, nullptr };
		delList del = { nullptr , nullptr };
		history* redoTop = nullptr;   // redo stack: ids of tracks that were brought back by undo
		srand(time(nullptr));
		string fileName = "playlist.txt";
		parse_file("playlist.txt", pl, lib);

		int choice = -1;
		while (choice != 0) {
			cout << endl << "============ MENU ============" << endl;
			cout << "1- print playlist and library" << endl;
			cout << "2- add a track" << endl;
			cout << "3- remove tracks added before a date" << endl;
			cout << "4- track with most similar tracks" << endl;
			cout << "5- delete a track" << endl;
			cout << "6- add track to library" << endl;
			cout << "7- remove track from library" << endl;
			cout << "8- move a track up/down" << endl;
			cout << "9- k most played tracks" << endl;
			cout << "10- sort library by last played" << endl;
			cout << "11- search by artist" << endl;
			cout << "12- remove unpopular tracks from library" << endl;
			cout << "13- undo last delete" << endl;
			cout << "14- save to file" << endl;
			cout << "15- compare sorting times" << endl;
			cout << "16- load tracks from a file" << endl;
			cout << "17- redo" << endl;
			cout << "0- exit" << endl;
			choice = readInt("choice: ");

			if (choice == 1) {
				printPlaylist(pl);
				printLibrary(lib);
			}
			else if (choice == 2) {
				int id = readInt("id: ");
				string title = readLine("title: ");
				string artist = readLine("artist: ");
				int duration = readInt("duration (sec): ");
				int nb = readInt("how many similar tracks: ");
				similar_Track* simHead = nullptr;
				similar_Track* last = nullptr;
				for (int i = 0; i < nb; i++) {
					similar_Track* s = new similar_Track;
					s->S_ID = readInt("  similar id: ");
					s->title = readLine("  similar title: ");
					s->artist = readLine("  similar artist: ");
					s->next = nullptr;
					if (simHead == nullptr) simHead = s;
					else last->next = s;
					last = s;
				}
				int after = readInt("insert after track id: ");
				addTrack(pl, id, title, artist, duration, time(nullptr), simHead, after);
			}
			else if (choice == 3) {
				string d = readLine("date (dd/mm/yyyy hh:mm): ");
				removeTracksBefore(pl, lib, parseDate(d));
			}
			else if (choice == 4) {
				Track* t = largestSim(&pl);
				if (t == nullptr) cout << "playlist is empty" << endl;
				else cout << t->T_ID << " | " << t->title << " | " << t->artist << endl;
			}
			else if (choice == 5) {
				if (deleteTrack(del, pl, lib, readInt("id: "))) {
					cout << "deleted" << endl;
					clearRedo(redoTop);   // a new delete makes the old redo list invalid
				}
			}
			else if (choice == 6) {
				addToLibrary(pl, lib, readInt("id: "));
			}
			else if (choice == 7) {
				removeFromLibrary(lib, readInt("id: "));
			}
			else if (choice == 8) {
				int id = readInt("id: ");
				string dir = readLine("up or down: ");
				moveTrack(pl, id, toLower(dir));
			}
			else if (choice == 9) {
				int c;
				libraryNode** top = topKPlayed(lib, readInt("k: "), c);
				for (int i = 0; i < c; i++)
					cout << top[i]->track->T_ID << " | " << top[i]->track->title << " | plays: " << top[i]->playCount << endl;
				delete[] top;
			}
			else if (choice == 10) {
				int m = readInt("1- insertion sort  2- merge sort: ");
				if (m == 1) insertionSortLib(lib);
				else mergeSortLib(lib);
				printLibrary(lib);
			}
			else if (choice == 11) {
				trackQueue q = searchArtist(pl, readLine("artist: "));
				if (q.front == nullptr) cout << "no track found" << endl;
				while (q.front != nullptr) {
					Track* t = dequeue(q);
					cout << t->T_ID << " | " << t->title << " | " << t->artist << endl;
				}
			}
			else if (choice == 12) {
				int r = removeUnpopular(lib, readInt("threshold: "));
				cout << r << " tracks removed from library" << endl;
			}
			else if (choice == 13) {
				int times1 = readInt("how many times u want to undo: ");
				undoDelete2(del, redoTop, pl, lib, times1);
			}
			else if (choice == 14) {
				if (saveToFile(fileName, pl, lib)) cout << "saved to " << fileName << endl;
			}
			else if (choice == 15) {
				compareSorts();
			}
			else if (choice == 16) {
				string name = readLine("file name: ");
				if (parse_file(name, pl, lib)) {
					fileName = name;
					cout << "file loaded" << endl;
				}
			}
			else if (choice == 17) {
				int times2 = readInt("how many times: ");
				redoDel(del, redoTop, pl, lib, times2);
			}
			else if (choice != 0) {
				cout << "wrong choice" << endl;
			}
		}

		freeAll(pl, lib);
		freeDeleted(del);
		clearRedo(redoTop);
		return 0;
	}
	string trim(string s) {
		size_t a = s.find_first_not_of(" \t\r\n");
		if (a == string::npos) return "";
		size_t b = s.find_last_not_of(" \t\r\n");
		return s.substr(a, b - a + 1);
	}

	string getField(string s, int n) {

		size_t start = 0;
		for (int i = 0; i < n; i++) {
			size_t pos = s.find(',', start);
			if (pos == string::npos) {
				return "";
			}
			start = pos + 1;
		}
		size_t end = s.find(',', start);
		if (end == string::npos) {
			end = s.length();
		}
		return trim(s.substr(start, end - start));
	}
	Track* findTrack(playlist& pl, int id) {
		Track* current = pl.head;
		while (current != nullptr) {
			if (current->T_ID == id) {
				return current;
			}
			current = current->next;
		}
		return nullptr;
	}

	void appendTrack(playlist& pl, Track* t) {
		if (pl.head == nullptr) {
			pl.head = t;
			pl.tail = t;
			t->prev = nullptr;
			t->next = nullptr;
		}
		else {
			pl.tail->next = t;
			t->prev = pl.tail;
			t->next = nullptr;
			pl.tail = t;
		}
	}

	time_t parseDate(string str) {
		// replace / and : with spaces then read the numbers
		for (size_t i = 0; i < str.length(); i++) {
			if (str[i] < '0' || str[i] > '9') str[i] = ' ';
		}
		istringstream in(str);
		int day = 0, month = 0, year = 0, hour = 0, minute = 0;
		in >> day >> month >> year >> hour >> minute;

		tm t = {};
		t.tm_mday = day;
		t.tm_mon = month - 1;
		t.tm_year = year - 1900;
		t.tm_hour = hour;
		t.tm_min = minute;
		t.tm_isdst = -1;
		return mktime(&t);
	}

	void appendSimilar(Track* current, similar_Track* s) {
		if (current->sT_head == nullptr) {
			current->sT_head = s;
		}
		else {
			similar_Track* temp = current->sT_head;
			while (temp->next != NULL) {
				temp = temp->next;
			}
			temp->next = s;
		}



	}
	void appendLibrary(libraryList& lib, libraryNode* t) {

		if (lib.head == nullptr) {
			lib.head = t;
			lib.tail = t;
			t->prev = nullptr;
			t->next = nullptr;
		}
		else {
			lib.tail->next = t;
			t->prev = lib.tail;
			t->next = nullptr;
			lib.tail = t;
		}

	}
	void printPlaylist(playlist& pl) {
		cout << "=== PLAYLIST ===" << endl;
		Track* p = pl.head;
		while (p != nullptr) {
			cout << p->T_ID << " | " << p->title << " | " << p->artist
				<< " | " << p->duration << "s" << endl;
			similar_Track* s = p->sT_head;
			while (s != nullptr) {
				cout << "     similar: " << s->S_ID << " | " << s->title
					<< " | " << s->artist << endl;
				s = s->next;
			}
			p = p->next;
		}
	}

	void printLibrary(libraryList& lib) {
		cout << "=== LIBRARY ===" << endl;
		libraryNode* n = lib.head;
		while (n != nullptr) {
			cout << n->track->T_ID << " | " << n->track->title
				<< " | liked: " << n->liked
				<< " | plays: " << n->playCount << endl;
			n = n->next;
		}
	}
	void printBackward(playlist& pl) {
		cout << "=== BACKWARD ===" << endl;
		Track* p = pl.tail;
		while (p != nullptr) {
			cout << p->T_ID << " ";
			p = p->prev;
		}
		cout << endl;
	}
	//- 201, Bohemian Rhapsody, Queen, 354, 03 / 10 / 2026 14:20
	//* 701, Don’t Stop Me Now, Queen
	//* 702, Under Pressure, Queen& David Bowie
	//#yes, 40, 15 / 10 / 2026 08:30
	//- 202, Blinding Lights, The Weeknd, 200, 05 / 10 / 2026 19 : 05
	//* 801, Save Your Tears, The Weeknd
	//* 802, Take On Me, a - ha
	//* 803, Physical, Dua Lipa
	//- 203, Lose Yourself, Eminem, 326, 07 / 10 / 2026 22 : 47
	//#no, 7, 18 / 10 / 2026 17:12

	bool parse_file(const string& name, playlist& pl, libraryList& lib) {
		ifstream in(name);
		if (!in) {
			cout << "could not open the file" << endl;
			return false;
		}

		string line;
		Track* current = nullptr;
		while (getline(in, line)) {
			if (line.empty()) continue;

			string rest = line.substr(1);

			if (line[0] == '-') {
				int id, duration;
				try {
					id = stoi(getField(rest, 0));
					duration = stoi(getField(rest, 3));
				}
				catch (...) {   // stoi throws if the text is not a number
					cout << "bad line skipped: " << line << endl;
					current = nullptr;
					continue;
				}
				string title = getField(rest, 1);
				string artist = getField(rest, 2);
				time_t date = parseDate(getField(rest, 4));
				if (findTrack(pl, id) != nullptr) {
					cout << "the Track is already in the playlist.Skipping this track." << endl;
					current = NULL;
				}
				else {
					Track* t = new Track;
					t->T_ID = id;
					t->title = title;
					t->artist = artist;
					t->duration = duration;
					t->addedAt = date;
					t->sT_head = nullptr;
					appendTrack(pl, t);
					current = t;
				}


			}
			else if (line[0] == '*') {
				if (current == nullptr) continue;

				similar_Track* s = new similar_Track;

				s->S_ID = atoi(getField(rest, 0).c_str());
				s->title = getField(rest, 1);
				s->artist = getField(rest, 2);
				s->next = nullptr;
				appendSimilar(current, s);

			}
			else if (line[0] == '#') {
				if (current == nullptr) continue;

				libraryNode* n = new libraryNode;
				n->track = current;
				n->liked = (getField(rest, 0) == "yes") ? 1 : 0;
				n->playCount = atoi(getField(rest, 1).c_str());
				n->lastPlayed = parseDate(getField(rest, 2));
				n->next = NULL;
				n->prev = NULL;
				appendLibrary(lib, n);

			}
		}
		in.close();
		return true;
	}

	void addTrack(playlist& pl, int id, string title, string artist, int duration, time_t addedAt, similar_Track* simHead, int afterID) {
		if (findTrack(pl, id)) {
			cout << "Track " << id << " already exists, not added." << endl;
			while (simHead != nullptr) {
				similar_Track* temp = simHead;
				simHead = simHead->next;
				delete temp;
			}

			return;
		}
		Track* n = new Track;
		n->T_ID = id;
		n->title = title;
		n->artist = artist;
		n->duration = duration;
		n->addedAt = addedAt;
		n->sT_head = simHead;
		n->next = nullptr;
		n->prev = nullptr;
		Track* after = findTrack(pl, afterID);
		if (after == nullptr) {
			if (pl.head == nullptr) appendTrack(pl, n);
			else {
				pl.head->prev = n;
				n->next = pl.head;
				pl.head = n;
			}
		}
		else {
			if (after->next == NULL) {
				appendTrack(pl, n);
			}
			else {
				n->next = after->next;
				after->next->prev = n;
				after->next = n;
				n->prev = after;
			}
		}
	}

	void removeLibraryEntry(libraryList& lib, Track* t) {
		libraryNode* n = lib.head;

		while (n != nullptr && n->track != t) {
			n = n->next;
		}
		if (n == nullptr) return;

		if (n->prev != nullptr) n->prev->next = n->next;
		else lib.head = n->next;

		if (n->next != nullptr) n->next->prev = n->prev;
		else lib.tail = n->prev;

		delete n;
	}

	void unlinkTrack(playlist& pl, Track* t) {
		if (t->prev != nullptr) t->prev->next = t->next;
		else pl.head = t->next;

		if (t->next != nullptr) t->next->prev = t->prev;
		else pl.tail = t->prev;
	}

	void freeTrack(Track* t) {
		similar_Track* s = t->sT_head;
		while (s != nullptr) {
			similar_Track* temp = s;
			s = s->next;
			delete temp;
		}
		delete t;
	}
	void removeTracksBefore(playlist& pl, libraryList& lib, time_t cutoff) {
		Track* p = pl.head;
		while (p != nullptr) {
			Track* nextTrack = p->next;
			if (p->addedAt < cutoff) {
				removeLibraryEntry(lib, p);       // while p still exists
				unlinkTrack(pl, p);
				freeTrack(p);
			}
			p = nextTrack;
		}
	}

	Track* largestSim(playlist* pl) {
		Track* max_track = nullptr;
		Track* n = pl->head;
		int count;
		int max_count = -1;
		while (n != NULL) {

			similar_Track* t = n->sT_head;
			count = 0;
			while (t != NULL) {
				count++;
				t = t->next;
			}
			if (count > max_count) {
				max_count = count;
				max_track = n;
			}
			else if (max_count == count) {
				if (max_track != NULL) {
					if (max_track->addedAt > n->addedAt) {
						max_track = n;
					}
				}
			}
			n = n->next;

		}
		return max_track;
	}
	libraryNode* findNode(libraryList& lib, Track* t) {
		libraryNode* l = lib.head;
		while (l != nullptr && l->track != t) {
			l = l->next;
		}
		if (l == nullptr) return nullptr;
		return l;
	}

	void unlinkNode(libraryList& lib, libraryNode* l) {
		libraryNode* tmp = lib.head;
		while (tmp != nullptr && tmp != l) {
			tmp = tmp->next;
		}
		if (tmp == nullptr) return;

		if (tmp->prev != nullptr) tmp->prev->next = tmp->next;
		else lib.head = tmp->next;

		if (tmp->next != nullptr) tmp->next->prev = tmp->prev;
		else lib.tail = tmp->prev;


	}
	void appendTrackDeleted(delList& del, libraryNode* l, Track* t , int tprev,int lprev ) {
		deletedDoublyNodes* d = new deletedDoublyNodes;
		d->libNode = l;
		d->libPrevID = lprev;
		d->track = t;
		d->prevID = tprev;
		if (del.head == nullptr) {
			del.head = d;
			d->next = nullptr;
			d->prev = nullptr;
			del.tail = d;
			return;
		}
		del.tail->next = d;
		d->next = nullptr;
		d->prev = del.tail;
		del.tail = d;
	}
	
	
	//void pushDeleted(libraryNode* l, Track* t, int tprev, int lprev) {
	//	deletedStack* d = new deletedStack;
	//	d->libNode = l;
	//	d->track = t;
	//	d->libPrevID = lprev;
	//	d->prevID = tprev;
	//	d->next = undoStack;
	//	undoStack = d;
	//}

	bool deleteTrack(delList& del, playlist& pl, libraryList& lib, int ID) {
		Track* t = findTrack(pl, ID);


		if (t == nullptr)
		{
			cout << "Track " << ID << " not found." << endl;
			return false;

		}
		int tprev = (t->prev != nullptr) ? t->prev->T_ID : -1;
		libraryNode* l = findNode(lib, t);
		int lprev = -1;
		if (l != nullptr && l->prev != nullptr)
			lprev = l->prev->track->T_ID;
		if (l != nullptr)
			unlinkNode(lib, l);

		unlinkTrack(pl, t);
		appendTrackDeleted(del , l,t,tprev,lprev);
		return true;
	}

	void addToLibrary(playlist& pl, libraryList& lib, int id) {
		Track* t = findTrack(pl, id);
		if (t == nullptr) {
			cout << "Track " << id << " does not exist." << endl;
			return;
		}
		libraryNode* l = findNode(lib, t);
		if (l != nullptr) {
			cout << "Track " << id << " is already in the library." << endl;
			return;
		}

		libraryNode* nl = new libraryNode;
		nl->track = t;
		nl->liked = false;
		nl->playCount = 0;
		nl->lastPlayed = time(nullptr); // crnt time and date
		nl->prev = nullptr;
		nl->next = nullptr;
		appendLibrary(lib, nl);
	}

	bool removeFromLibrary(libraryList& lib, int id) {
		libraryNode* n = lib.head;
		while (n != nullptr && n->track->T_ID != id) {
			n = n->next;
		}
		if (n == nullptr) {
			cout << "track " << id << " is not in the library." << endl;
			return false;
		}

		unlinkNode(lib, n);
		delete n;
		return true;

	}
	// 8     a->p->t->b

	void swapTracks(playlist& pl, Track* p, Track* t) {

		Track* a = p->prev;
		Track* b = t->next;
		t->prev = a;
		if (a != nullptr) {
			a->next = t;
		}
		else
			pl.head = t;
		t->next = p;
		p->prev = t;
		p->next = b;
		if (b != nullptr) {
			b->prev = p;
		}
		else
			pl.tail = p;



	}

	bool moveTrack(playlist& pl, int id, string direction) {
		Track* t = findTrack(pl, id);

		if (t == nullptr) {
			cout << "Track " << id << " wasn't found in the playlist" << endl;
			return false;
		}

		if (direction == "up" && t->prev != nullptr) {
			swapTracks(pl, t->prev, t);
		}
		else if (direction == "up" && t->prev == nullptr) {
			cout << "cant move track " << id << " up, it is the head" << endl;
			return false;
		}
		else if (direction == "down" && t->next != nullptr) {
			swapTracks(pl, t, t->next);
		}
		else if (direction == "down" && t->next == nullptr) {
			cout << "cant move track " << id << " down, it is the tail" << endl;
			return false;
		}
		else {
			cout << "invalid direction, use up or down" << endl;
			return false;
		}

		return true;


	}

	// 9   o(n) 

	libraryNode** topKPlayed(libraryList& lib, int k, int& count) {
		count = 0;
		if (k <= 0) return nullptr;
		libraryNode* n = lib.head;
		libraryNode** result = new libraryNode * [k];
		while (n != nullptr) {
			bool full = (count == k);

			if (!full || result[k - 1]->playCount < n->playCount) {
				int j = full ? k - 1 : count;
				while (j > 0 && result[j - 1]->playCount < n->playCount) {
					result[j] = result[j - 1];
					j--;
				}
				result[j] = n;
				if (!full) count++;
			}
			n = n->next;
		}
		return result;
	}

	

	void freeAll(playlist& pl, libraryList& lib) {
		libraryNode* l = lib.head;
		while (l != nullptr) {
			libraryNode* nextNode = l->next;
			delete l;
			l = nextNode;
		}
		lib.head = lib.tail = nullptr;

		Track* t = pl.head;
		while (t != nullptr) {
			Track* nextTrack = t->next;
			freeTrack(t);
			t = nextTrack;
		}
		pl.head = pl.tail = nullptr;

		
	}

	// 10 

	// insertion sort O(n^2)
	void insertionSortLib(libraryList& lib) {
		if (lib.head == nullptr) return;
		libraryNode* cur = lib.head->next;
		while (cur != nullptr) {
			libraryNode* nextNode = cur->next;
			libraryNode* p = cur->prev;
			while (p != nullptr && p->lastPlayed < cur->lastPlayed) {
				p = p->prev;
			}
			if (p != cur->prev) {
				// take cur out
				cur->prev->next = cur->next;
				if (cur->next != nullptr) cur->next->prev = cur->prev;
				else lib.tail = cur->prev;
				// put it after p
				if (p == nullptr) {
					cur->prev = nullptr;
					cur->next = lib.head;
					lib.head->prev = cur;
					lib.head = cur;
				}
				else {
					cur->next = p->next;
					cur->prev = p;
					p->next->prev = cur;
					p->next = cur;
				}
			}
			cur = nextNode;
		}
	}

	// merge sort O(n log n)
	libraryNode* splitList(libraryNode* head) {
		libraryNode* slow = head;
		libraryNode* fast = head->next;
		while (fast != nullptr && fast->next != nullptr) {
			slow = slow->next;
			fast = fast->next->next;
		}
		libraryNode* second = slow->next;
		slow->next = nullptr;
		return second;
	}

	libraryNode* mergeLists(libraryNode* a, libraryNode* b) {
		libraryNode temp;
		temp.next = nullptr;
		libraryNode* last = &temp;
		while (a != nullptr && b != nullptr) {
			if (a->lastPlayed >= b->lastPlayed) {
				last->next = a;
				a = a->next;
			}
			else {
				last->next = b;
				b = b->next;
			}
			last = last->next;
		}
		if (a != nullptr) last->next = a;
		else last->next = b;
		return temp.next;
	}

	libraryNode* mergeSortRec(libraryNode* head) {
		if (head == nullptr || head->next == nullptr) return head;
		libraryNode* second = splitList(head);
		head = mergeSortRec(head);
		second = mergeSortRec(second);
		return mergeLists(head, second);
	}

	void mergeSortLib(libraryList& lib) {
		lib.head = mergeSortRec(lib.head);
		// merge only fixed next, fix prev and tail
		libraryNode* p = nullptr;
		libraryNode* n = lib.head;
		while (n != nullptr) {
			n->prev = p;
			p = n;
			n = n->next;
		}
		lib.tail = p;
	}

	// 11 search by artist (queue)

	void enqueue(trackQueue& q, Track* t) {
		queueNode* n = new queueNode;
		n->track = t;
		n->next = nullptr;
		if (q.rear == nullptr) {
			q.front = n;
			q.rear = n;
		}
		else {
			q.rear->next = n;
			q.rear = n;
		}
	}

	Track* dequeue(trackQueue& q) {
		if (q.front == nullptr) return nullptr;
		queueNode* n = q.front;
		Track* t = n->track;
		q.front = q.front->next;
		if (q.front == nullptr) q.rear = nullptr;
		delete n;
		return t;
	}

	string toLower(string s) {
		for (size_t i = 0; i < s.length(); i++) {
			s[i] = tolower((unsigned char)s[i]);
		}
		return s;
	}

	trackQueue searchArtist(playlist& pl, string sub) {
		trackQueue q = { nullptr, nullptr };
		sub = toLower(sub);
		Track* t = pl.head;
		while (t != nullptr) {
			bool found = toLower(t->artist).find(sub) != string::npos;
			similar_Track* s = t->sT_head;
			while (!found && s != nullptr) {
				if (toLower(s->artist).find(sub) != string::npos) found = true;
				s = s->next;
			}
			if (found) enqueue(q, t);
			t = t->next;
		}
		return q;
	}

	// 12

	int removeUnpopular(libraryList& lib, int threshold) {
		int count = 0;
		libraryNode* n = lib.head;
		while (n != nullptr) {
			libraryNode* nextNode = n->next;
			if (!n->liked && n->playCount < threshold) {
				unlinkNode(lib, n);
				delete n;
				count++;
			}
			n = nextNode;
		}
		return count;
	}

	// 13 undo (pop)

	
	bool undoDelete2(delList& del, history*& redoTop, playlist& pl, libraryList& lib, int times) {
		while (times > 0) {
			if (del.tail == nullptr) {
				cout << "nothing to undo" << endl;
				return false;
			}
			// pop the last deleted node from the end of the list
			deletedDoublyNodes* dt = del.tail;
			del.tail = del.tail->prev;
			if (del.tail != nullptr) del.tail->next = nullptr;
			else del.head = nullptr;      // list is empty now (this was the crash)
			Track* t = dt->track;
			if (findTrack(pl, t->T_ID) != nullptr) {
				cout << "cant undo, track " << t->T_ID << " already exists" << endl;
				freeTrack(t);
				delete dt->libNode;
				delete dt;
				return false;
			}
			Track* before = nullptr;
			if (dt->prevID != -1) before = findTrack(pl, dt->prevID);
			if (before == nullptr) {
				t->prev = nullptr;
				t->next = pl.head;
				if (pl.head != nullptr) pl.head->prev = t;
				else pl.tail = t;
				pl.head = t;
			}
			else {
				t->prev = before;
				t->next = before->next;
				if (before->next != nullptr) before->next->prev = t;
				else pl.tail = t;
				before->next = t;
			}
			// back in the library if it was there
			libraryNode* l = dt->libNode;
			if (l != nullptr) {
				libraryNode* lbefore = nullptr;
				if (dt->libPrevID != -1) {
					Track* pt = findTrack(pl, dt->libPrevID);
					if (pt != nullptr) lbefore = findNode(lib, pt);
				}
				if (lbefore == nullptr) {
					l->prev = nullptr;
					l->next = lib.head;
					if (lib.head != nullptr) lib.head->prev = l;
					else lib.tail = l;
					lib.head = l;
				}
				else {
					l->prev = lbefore;
					l->next = lbefore->next;
					if (lbefore->next != nullptr) lbefore->next->prev = l;
					else lib.tail = l;
					lbefore->next = l;
				}
			}
			cout << "track " << t->T_ID << " is back" << endl;
			pushRedo(redoTop, t->T_ID);   // remember it so redo can delete it again
			delete dt;
			times--;
		}
		return true;
	}
	
	//bool undoDelete(playlist& pl, libraryList& lib) {
	//	if (undoStack == nullptr) {
	//		cout << "nothing to undo" << endl;
	//		return false;
	//	}
	//	deletedStack* top = undoStack;
	//	undoStack = undoStack->next;
	//	Track* t = top->track;

	//	if (findTrack(pl, t->T_ID) != nullptr) {
	//		cout << "cant undo, track " << t->T_ID << " already exists" << endl;
	//		freeTrack(t);
	//		delete top->libNode;
	//		delete top;
	//		return false;
	//	}

	//	// back in the playlist after the track that was before it
	//	Track* before = nullptr;
	//	if (top->prevID != -1) before = findTrack(pl, top->prevID);
	//	if (before == nullptr) {
	//		t->prev = nullptr;
	//		t->next = pl.head;
	//		if (pl.head != nullptr) pl.head->prev = t;
	//		else pl.tail = t;
	//		pl.head = t;
	//	}
	//	else {
	//		t->prev = before;
	//		t->next = before->next;
	//		if (before->next != nullptr) before->next->prev = t;
	//		else pl.tail = t;
	//		before->next = t;
	//	}

	//	// back in the library if it was there
	//	libraryNode* l = top->libNode;
	//	if (l != nullptr) {
	//		libraryNode* lbefore = nullptr;
	//		if (top->libPrevID != -1) {
	//			Track* pt = findTrack(pl, top->libPrevID);
	//			if (pt != nullptr) lbefore = findNode(lib, pt);
	//		}
	//		if (lbefore == nullptr) {
	//			l->prev = nullptr;
	//			l->next = lib.head;
	//			if (lib.head != nullptr) lib.head->prev = l;
	//			else lib.tail = l;
	//			lib.head = l;
	//		}
	//		else {
	//			l->prev = lbefore;
	//			l->next = lbefore->next;
	//			if (lbefore->next != nullptr) lbefore->next->prev = l;
	//			else lib.tail = l;
	//			lbefore->next = l;
	//		}
	//	}
	//	cout << "track " << t->T_ID << " is back" << endl;
	//	delete top;
	//	return true;
	//}

	// 14 write to file

	string dateToString(time_t t) {
		tm d;
#ifdef _WIN32
		localtime_s(&d, &t);
#else
		localtime_r(&t, &d);
#endif
		char buf[32];
		strftime(buf, sizeof(buf), "%d/%m/%Y %H:%M", &d);
		return string(buf);
	}

	bool saveToFile(const string& name, playlist& pl, libraryList& lib) {
		ofstream out(name);
		if (!out) {
			cout << "could not open the file" << endl;
			return false;
		}
		Track* t = pl.head;
		while (t != nullptr) {
			out << "-" << t->T_ID << ", " << t->title << ", " << t->artist << ", " << t->duration << ", " << dateToString(t->addedAt) << endl;
			similar_Track* s = t->sT_head;
			while (s != nullptr) {
				out << "*" << s->S_ID << ", " << s->title << ", " << s->artist << endl;
				s = s->next;
			}
			libraryNode* l = findNode(lib, t);
			if (l != nullptr) {
				out << "#" << (l->liked ? "yes" : "no") << ", " << l->playCount << ", " << dateToString(l->lastPlayed) << endl;
			}
			t = t->next;
		}
		out.close();
		return true;
	}

	// test files for the sorting comparison (every track is in the library)

	void generateFile(const string& name, int n) {
		ofstream out(name);
		char d[32];
		for (int i = 1; i <= n; i++) {
			snprintf(d, sizeof(d), "%02d/%02d/%04d %02d:%02d", 1 + rand() % 28, 1 + rand() % 12, 2020 + rand() % 7, rand() % 24, rand() % 60);
			out << "-" << i << ", Track " << i << ", Artist " << rand() % 500 << ", " << 120 + rand() % 300 << ", " << d << "\n";
			int nb = rand() % 4;
			for (int j = 0; j < nb; j++)
				out << "*" << 100000 + rand() % 900000 << ", Song " << j << ", Artist " << rand() % 500 << "\n";
			snprintf(d, sizeof(d), "%02d/%02d/%04d %02d:%02d", 1 + rand() % 28, 1 + rand() % 12, 2020 + rand() % 7, rand() % 24, rand() % 60);
			out << "#" << (rand() % 2 ? "yes" : "no") << ", " << rand() % 200 << ", " << d << "\n";
		}
		out.close();
	}

	void compareSorts() {
		int sizes[3] = { 1000, 10000, 50000 };
		cout << "tracks | insertion (ms) | merge (ms)" << endl;
		for (int i = 0; i < 3; i++) {
			string name = "tracks_" + to_string(sizes[i]) + ".txt";
			generateFile(name, sizes[i]);
			cout << "loading " << name << "..." << endl;

			playlist p1 = { nullptr, nullptr };
			libraryList l1 = { nullptr, nullptr };
			parse_file(name, p1, l1);
			clock_t s1 = clock();
			insertionSortLib(l1);
			double t1 = 1000.0 * (clock() - s1) / CLOCKS_PER_SEC;
			freeAll(p1, l1);

			playlist p2 = { nullptr, nullptr };
			libraryList l2 = { nullptr, nullptr };
			parse_file(name, p2, l2);
			clock_t s2 = clock();
			mergeSortLib(l2);
			double t2 = 1000.0 * (clock() - s2) / CLOCKS_PER_SEC;
			freeAll(p2, l2);

			cout << sizes[i] << " | " << t1 << " | " << t2 << endl;
		}
	}

	// input helpers for the menu

	int readInt(string msg) {
		string line;
		while (true) {
			cout << msg;
			getline(cin, line);
			try {
				return stoi(line);
			}
			catch (...) {
				cout << "enter a number" << endl;
			}
		}
	}

	string readLine(string msg) {
		string line;
		cout << msg;
		getline(cin, line);
		return trim(line);
	}
	// 17 redo (stack of track ids)
	// undo pushes the id of the track it brought back,
	// redo pops that id and deletes the track again.

	void pushRedo(history*& top, int id) {
		history* n = new history;
		n->tid = id;
		n->next = top;
		top = n;
	}

	int popRedo(history*& top) {
		if (top == nullptr) return -1;   // stack is empty
		history* n = top;
		int id = n->tid;
		top = top->next;
		delete n;
		return id;
	}

	void clearRedo(history*& top) {
		while (top != nullptr) popRedo(top);
	}

	void redoDel(delList& del, history*& redoTop, playlist& pl, libraryList& lib, int times) {
		while (times > 0) {
			int id = popRedo(redoTop);
			if (id == -1) {
				cout << "nothing to redo" << endl;
				return;
			}
			if (deleteTrack(del, pl, lib, id))
				cout << "track " << id << " deleted again" << endl;
			times--;
		}
	}

	// free the tracks that are still waiting in the undo list
	void freeDeleted(delList& del) {
		deletedDoublyNodes* d = del.head;
		while (d != nullptr) {
			deletedDoublyNodes* nextNode = d->next;
			freeTrack(d->track);
			delete d->libNode;   // deleting nullptr is safe
			delete d;
			d = nextNode;
		}
		del.head = del.tail = nullptr;
	}