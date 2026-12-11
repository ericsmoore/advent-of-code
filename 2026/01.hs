import Data.List
import Data.Ord

sortOccurs :: [Int] -> [[Int]]
sortOccurs = sortOn length . group . sort

partOne :: [Int] -> Int
partOne = product . map head . take 3 . reverse . sortOccurs

partTwo :: [Int] -> Int
partTwo = product . map head . take 3 . sortOccurs

main :: IO ()
main = do
  ids <- readFile "ids.txt"
  let ls = map read (lines ids) :: [Int]
  print (partOne ls)
  print (partTwo ls)
