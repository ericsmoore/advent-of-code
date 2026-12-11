import Data.List

sortOccurs :: [Int] -> [Int]
sortOccurs = map head . sortOn length . group . sort

partOne :: [Int] -> Int
partOne = product . take 3 . reverse . sortOccurs

partTwo :: [Int] -> Int
partTwo = product . take 3 . sortOccurs

main :: IO ()
main = do
  ids <- readFile "ids.txt"
  let ls = map read (lines ids) :: [Int]
  print (partOne ls)
  print (partTwo ls)
