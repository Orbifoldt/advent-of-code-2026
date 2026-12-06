# Day 06 - part 2
Solved it manually. Idea is that we have a "current" set of coordinates, and a target set of coordinates. We find the target coordinates of '2026' by looking at the distances between points, as these distance would not change with the allowed operations (mirror in diagonal, mirror in x or in y)

```
TARGET COORDINATES
1 -> (47, 30)
2 -> (29, 59)
3 -> (56, 35)
2026 -> (??, ??)
```

Used GraphViz via [https://graphvizonline.net](https://graphvizonline.net) with the "neato" engine.

The graph:
![00-graphviz.svg](00-graphviz.svg)

From here used ctrl+F to find 2026, and 1, 2 and 3.
![01-current_view.png](01-current_view.png)

Noticed that the distances in x and y between the points 1 and 3 were flipped when comparing to the target coordinates(same for between 1 and 2, and between 2 and 3), so I flipped the x and y in the current coordinates.
![02-transposed.png](02-transposed.png)

Now you can see that the sign of the difference in x coordinates is incorrect (but y is correct), so final step is to flip the sign of x. Since the grid is 41 nodes wide I did this with mapping x to 41 - x (but just x to -x would have worked too). Then we get:
![03-mirrored.png](03-mirrored.png)

Now, the only difference between the current and target coordinate system is a translation in x and y. The answer was found by getting the difference vector between the points `1` and `2026` in the current coordinate system, then adding that to the target coordinates of `1` to get the target coordinate of `2026`


## Note on automation
You could map the graph to a grid by starting in a corner and walking along an edge (i.e. nodes with degree 3) till the next corner, then continuing down the next edge, etc. Then, using a distance map from one corner you can fill in the rest by going diagonal by diagonal (the constant distance levels, measure from the corner). 

Then, you'd need to determine what kind of transformation is required to get from current to target coordinate systems, probably in the same steps as I did above: check if x and y should flip, then check if x or y should be mirrored, and then finally apply the translation.