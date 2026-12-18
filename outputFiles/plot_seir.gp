set terminal pngcairo size 1200,800
set output "outputFiles/seir-model.png"

set title "seir-model sim without network"
set xlabel "days"
set ylabel "number of people"

set grid
plot "outputFiles/chatgpt_data.txt" using 1:2 smooth csplines with lines lw 2 lc rgb "blue" title "S", \
     "outputFiles/chatgpt_data.txt" using 1:2 with points pt 7 ps 0.7 lc rgb "blue" notitle, \
     "outputFiles/chatgpt_data.txt" using 1:3 smooth csplines with lines lw 2 lc rgb "yellow" title "E", \
     "outputFiles/chatgpt_data.txt" using 1:3 with points pt 7 ps 0.7 lc rgb "yellow" notitle, \
     "outputFiles/chatgpt_data.txt" using 1:4 smooth csplines with lines lw 2 lc rgb "red" title "I", \
     "outputFiles/chatgpt_data.txt" using 1:4 with points pt 7 ps 0.7 lc rgb "red" notitle, \
     "outputFiles/chatgpt_data.txt" using 1:5 smooth csplines with lines lw 2 lc rgb "green" title "R", \
     "outputFiles/chatgpt_data.txt" using 1:5 with points pt 7 ps 0.7 lc rgb "green" notitle
