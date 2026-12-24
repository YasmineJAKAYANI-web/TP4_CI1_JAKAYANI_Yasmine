CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
OBJ = Equipement.o PosteTravail.o Serveur.o EquipementReseau.o ParcInformatique.o main.o

gestion_parc: $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp *.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJ) gestion_parc

.PHONY: clean
