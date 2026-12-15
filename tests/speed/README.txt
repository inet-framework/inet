SPEED TESTS FOR INET
====================

The speed tests compare the number of CPU instructions of the showcase
simulations with the stored numbers in store.json. The intended audience of this
document are the maintainers of the INET Framework.

Run all speed tests with the following command:

$ opp_run_speed_tests

For more details on command line options, run:

$ opp_run_speed_tests -h

The test framework is in opp_repl. Its documentation describes the required
system settings, the store, and the rules for repeatable measurements:

https://github.com/omnetpp/opp_repl/blob/main/doc/speed_tests.md

A test fails if the number of CPU instructions differs from the stored number by
more than 3 % (max_relative_error in inet.opp). The update changes only the
numbers that differ by more than this limit.

The report gives the difference of each test as a percentage, where a positive
number means more instructions. The line with the number of passed tests also
gives the change of the complete suite: the geometric mean, in which each test
has the same weight, and the total, which the long simulations decide. The
summary page of a run of the workflow speed-tests.yml shows the same numbers.
Look at the geometric mean also when all tests pass: it shows a change of many
simulations that is below the limit of each test.

Update the stored numbers with the following command:

$ opp_update_speed_test_results

Record the stored numbers only in the environment of the CI jobs: an Ubuntu
container of their release, with the packages of
_scripts/github/install-packages.sh and the build scripts of _scripts/github.
Another compiler version changes the number of instructions of some simulations
by more than 10 %.

INET needs some more rules:

1. Configure OMNeT++ Features

Disable Qtenv, Osg, Parsim and other unnecessary optional OMNeT++ features. Some
of these features link with several additional libraries that may affect
performance. For example, linking with pthread library might decrease the
performance of std::shared_ptr by using locking to provide atomic operations for
the reference counter.

2. Configure INET Features

Disable VOIP, visualization, and other unnecessary optional INET features.
Some of these features link with several additional libraries that may affect
performance.

3. Disable Self Checking

Disable all self checking code that would unnecessarily affect the measurement
results. Even if these would be included in the final product, they don't change
the output of the program during the measurement. For example, the INET packet
API contains two sets of self checking operations, see Chunk.h for more details.
