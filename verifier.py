from cgshop2025_pyutils.data_schemas.instance import Cgshop2025Instance

from cgshop2025_pyutils.data_schemas.solution import Cgshop2025Solution

from cgshop2025_pyutils import verify

import json
import os


instances = "challenge_instances_cgshop25"

results = "../best_results"

# Holds the steiner count and obtuse triangles.
steiner_count = 0
obtuse_triangles = 0
solved_count = 0
test_count = len(os.listdir(results))

# Goes through the results.
for result in os.listdir(results):
  # Sets the input file path
  input_filepath = os.path.join(instances, result.replace(".solution.json", ".json"))
  output_filepath = os.path.join(results, result)
  print(result)
  with open(input_filepath, 'r') as file:

    data_in = json.load(file)



  with open(output_filepath, 'r') as file:

    data_out = json.load(file)




  instance = Cgshop2025Instance(

              instance_uid=data_in["instance_uid"],

              num_points=data_in["num_points"],

              points_x=data_in["points_x"],

              points_y=data_in["points_y"],

              region_boundary=data_in["region_boundary"],

              num_constraints=data_in["num_constraints"],

              additional_constraints=data_in["additional_constraints"],

            )



  solution = Cgshop2025Solution (

                content_type="CG_SHOP_2025_Solution",

                instance_uid=data_out["instance_uid"],

                steiner_points_x=data_out["steiner_points_x"],

                steiner_points_y=data_out["steiner_points_y"],

                edges=data_out["edges"],

              )

  result = verify(instance, solution, strict=True)



  if result.num_obtuse_triangles != -1:

    print(f"No. obtuse triangles: {result.num_obtuse_triangles}\nNo. Steiner points: {result.num_steiner_points}")

  else:

    print("Errors:")

    for err in result.errors: print(f"- {err}")
  
  obtuse_triangles+=result.num_obtuse_triangles
  steiner_count+=result.num_steiner_points

  if result.num_obtuse_triangles == 0:
    solved_count+=1

print(f"\nAverage number of obtuse triangles : {obtuse_triangles/test_count}")
print(f"Average number of steiner points added : {steiner_count/test_count}")
print(f"Instances solved : {solved_count}/{test_count}")
