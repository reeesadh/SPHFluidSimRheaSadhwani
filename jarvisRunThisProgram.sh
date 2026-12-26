echo "frying memory in . . ."
echo "3"
echo "2"
echo "1"
clang++ main.cpp glad.o -I$(brew --prefix)/include -I./include -L$(brew --prefix)/lib -lglfw -o app && ./app