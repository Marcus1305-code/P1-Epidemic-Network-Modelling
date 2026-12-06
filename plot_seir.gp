set terminal pngcairo size 1200,800
set output "seir-model.png"

set title "seir-model sim without network"
set xlabel "days"
set ylabel "number of people"

set grid

plot "chatgpt_data.txt" using 1:2 with linespoints lw 2 title "s", \
     "chatgpt_data.txt" using 1:3 with linespoints lw 2 title "e", \
     "chatgpt_data.txt" using 1:4 with linespoints lw 2 title "i", \
     "chatgpt_data.txt" using 1:5 with linespoints lw 2 title "r"
