AddressBook.exe: main.o addressbook.o helper_functions.o populate.o 
	gcc -o AddressBook.exe main.o addressbook.o helper_functions.o populate.o
main.o: main.c
	gcc -c main.c
addressbook.o: addressbook.c
	gcc -c addressbook.c
helper_functions.o: helper_functions.c
	gcc -c helper_functions.c
populate.o: populate.c
	gcc -c populate.c
clean:
	rm *.o *.exe