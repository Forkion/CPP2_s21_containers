GPP = g++ -Wall -Werror -Wextra -std=c++17
TEST_FLAGS = -lgtest -lpthread -lgtest_main
GCOV_FLAGS = -fprofile-arcs -ftest-coverage --coverage
VALGRIND = valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes --quiet -s
GCOV_DIR = ./report/
TEST = test
GCOV_TEST = $(GCOV_DIR)$(TEST)
TEST_CPP = $(wildcard part*/test/s21_part*_test.cpp)
TEST_FILES = $(wildcard part*/test/*.cpp)
SRC_CPP = $(wildcard part*/*.cpp)
HEADERS = $(wildcard part*/*.h) $(wildcard part*/test/*.h)

all: clean gcov_report

gcov_report: $(TEST_CPP)
	$(GPP) -g -fno-inline $^ $(TEST_FLAGS) -o $(TEST) $(GCOV_FLAGS)
	@./$(TEST)
	lcov -t "gcov_report" -o tests.info --no-external -c -d .
	genhtml -o tests tests.info
	-open ./tests/index.html
	@rm -rf *.gcda *.gcno *.info *.o *.exe ./test

$(TEST): clean compile_test
	./$@

compile_test: $(TEST_CPP)
	$(GPP) $^ $(TEST_FLAGS) -o $(TEST)

debug: $(TEST_CPP)
	$(GPP) $^ $(TEST_FLAGS) -g -o $(TEST)
	gdb ./$(TEST)

valgrind_test: clean compile_test
	$(VALGRIND) ./test

docker:
	@docker build -t ubuntu_gpp:1.0 .
	@docker run -d --name s21_containers ubuntu_gpp:1.0 sleep infinity
	@docker cp ./ s21_containers:/app/
	@docker exec --workdir=/app s21_containers bash -c "chmod +x /app/* && make gcov_report"
	@docker cp s21_containers:/app/tests ./
	@docker rm -f s21_containers

style:
	clang-format -n -style=Google $(TEST_FILES) $(SRC_CPP) $(HEADERS)

clang:
	clang-format -i -style=Google $(TEST_FILES) $(SRC_CPP) $(HEADERS)

clean:
	rm -rf $(TEST) $(GCOV_DIR) report *.o *.a *.gch ./*/*.gch *.gcno *.gcda ./tests *.out

.PHONY: clean $(TEST) gcov_report
