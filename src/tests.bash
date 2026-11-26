# One coder, should complete 3 compilations
./codexion 1 800 200 200 200 3 50 fifo

# Two coders, FIFO
./codexion 2 800 200 200 200 3 50 fifo

# Five coders, FIFO
./codexion 5 800 200 200 200 3 50 fifo

# Five coders, EDF
./codexion 5 800 200 200 200 3 50 edf
#
# Immediate burnout
./codexion 1 100 200 100 100 3 50 fifo

# Very short cooldown
./codexion 5 800 200 200 200 5 1 fifo

# Long cooldown
./codexion 5 1500 200 200 200 3 500 fifo

# Only one required compilation
./codexion 4 800 200 200 200 1 50 edf

# A lot of stuff happening 
./codexion 10 1000 200 100 100 5 100 edf

# Run a test 50 times
for i in $(seq 1 50); do
	./codexion 5 800 200 200 200 3 50 edf > /dev/null || break
	echo "iter $i done"
done
